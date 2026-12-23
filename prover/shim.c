/*
 * BAIFAIProver C11 OS, Reference-Counted Value Heap, & Streaming Journal Shim
 * Links against generated C11 from pure 62-opcode BAIFAI (`prover/prover.bfc`).
 */
#define _DARWIN_C_SOURCE 1
#define _POSIX_C_SOURCE 200809L

#include "ktr_abi.h"

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif

/* =========================================================================
 * 1. Error Handling & Small Utilities
 * ========================================================================= */

typedef struct Err {
    char msg[512];
} Err;

static inline bool set_err(Err *e, const char *s) {
    if (e) {
        size_t n = strlen(s);
        if (n >= sizeof(e->msg)) n = sizeof(e->msg) - 1;
        memcpy(e->msg, s, n);
        e->msg[n] = '\0';
    }
    return false;
}

static bool set_err_fmt_s(Err *e, const char *prefix, const char *arg) {
    if (e) snprintf(e->msg, sizeof(e->msg), "%s%s", prefix, arg);
    return false;
}

static bool set_err_fmt_u64(Err *e, const char *prefix, uint64_t v) {
    if (e) snprintf(e->msg, sizeof(e->msg), "%s%llu", prefix, (unsigned long long)v);
    return false;
}

static bool set_err_errno(Err *e, const char *ctx) {
    if (e) {
        if (ctx && ctx[0]) snprintf(e->msg, sizeof(e->msg), "%s: %s", ctx, strerror(errno));
        else snprintf(e->msg, sizeof(e->msg), "%s", strerror(errno));
    }
    return false;
}

static inline ktr_val_t vi(int64_t x) {
    ktr_val_t v = {KTR_V_I64, 0, 0, x, NULL};
    return v;
}

static inline ktr_val_t vb_bool(bool b) {
    ktr_val_t v = {KTR_V_BOOL, 0, 0, b ? 1 : 0, NULL};
    return v;
}

static inline ktr_val_t vb_bytes(const uint8_t *p, size_t n) {
    ktr_val_t v = {KTR_V_BYTES, 0, (uint32_t)n, 0, p};
    return v;
}

static inline ktr_val_t vb_str(const char *s, size_t n) {
    ktr_val_t v = {KTR_V_STR, 0, (uint32_t)n, 0, s};
    return v;
}

static inline ktr_val_t kv_tup(ktr_val_t t, uint32_t idx) {
    return ((const ktr_val_t *)t.ptr)[idx];
}

static inline ktr_val_t kv_pay(ktr_val_t s) {
    return *((const ktr_val_t *)s.ptr);
}

static char *dup_kv_str(ktr_val_t s, size_t *out_len) {
    char *p = (char *)malloc((size_t)s.len + 1u);
    if (!p) abort();
    if (s.len > 0) memcpy(p, s.ptr, s.len);
    p[s.len] = '\0';
    if (out_len) *out_len = s.len;
    return p;
}

/* =========================================================================
 * 2. Pure BAIFAI SHA-256 Streaming Wrapper (O(1) Arena Memory)
 * ========================================================================= */

static inline uint32_t read_be32(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  | (uint32_t)p[3];
}

static inline int64_t read_be64_pair(const uint8_t *p) {
    uint64_t hi = read_be32(p);
    uint64_t lo = read_be32(p + 4);
    return (int64_t)((hi << 32) | lo);
}

static void prover_sha256(const uint8_t *data, size_t len, uint8_t out_raw[32], char out_hex[65]) {
    ktr_arena_reset();
    ktr_val_t st = ktr_sha256_init();
    int64_t h0 = kv_tup(st, 0).i;
    int64_t h1 = kv_tup(st, 1).i;
    int64_t h2 = kv_tup(st, 2).i;
    int64_t h3 = kv_tup(st, 3).i;

    size_t pos = 0;
    while (pos + 64 <= len) {
        const uint8_t *b = data + pos;
        ktr_arena_reset();
        st = ktr_sha256_block(
            vi(h0), vi(h1), vi(h2), vi(h3),
            vi(read_be64_pair(b + 0)),  vi(read_be64_pair(b + 8)),
            vi(read_be64_pair(b + 16)), vi(read_be64_pair(b + 24)),
            vi(read_be64_pair(b + 32)), vi(read_be64_pair(b + 40)),
            vi(read_be64_pair(b + 48)), vi(read_be64_pair(b + 56)));
        h0 = kv_tup(st, 0).i;
        h1 = kv_tup(st, 1).i;
        h2 = kv_tup(st, 2).i;
        h3 = kv_tup(st, 3).i;
        pos += 64;
    }

    uint8_t tail[128];
    memset(tail, 0, sizeof(tail));
    size_t rem = len - pos;
    if (rem > 0) memcpy(tail, data + pos, rem);
    tail[rem] = 0x80u;
    size_t tail_len = (rem < 56) ? 64u : 128u;
    uint64_t bit_len = (uint64_t)len * 8ULL;
    for (int k = 0; k < 8; k++) {
        tail[tail_len - 1u - (size_t)k] = (uint8_t)(bit_len >> (8 * k));
    }
    for (size_t off = 0; off < tail_len; off += 64) {
        const uint8_t *b = tail + off;
        ktr_arena_reset();
        st = ktr_sha256_block(
            vi(h0), vi(h1), vi(h2), vi(h3),
            vi(read_be64_pair(b + 0)),  vi(read_be64_pair(b + 8)),
            vi(read_be64_pair(b + 16)), vi(read_be64_pair(b + 24)),
            vi(read_be64_pair(b + 32)), vi(read_be64_pair(b + 40)),
            vi(read_be64_pair(b + 48)), vi(read_be64_pair(b + 56)));
        h0 = kv_tup(st, 0).i;
        h1 = kv_tup(st, 1).i;
        h2 = kv_tup(st, 2).i;
        h3 = kv_tup(st, 3).i;
    }

    ktr_arena_reset();
    if (out_raw) {
        ktr_val_t rb = ktr_sha256_state_to_bytes(vi(h0), vi(h1), vi(h2), vi(h3));
        memcpy(out_raw, rb.ptr, 32);
    }
    if (out_hex) {
        ktr_val_t rh = ktr_sha256_state_to_hex(vi(h0), vi(h1), vi(h2), vi(h3));
        memcpy(out_hex, rh.ptr, 64);
        out_hex[64] = '\0';
    }
    ktr_arena_reset();
}

/* =========================================================================
 * 3. File System & Atomic File Helpers
 * ========================================================================= */

static bool read_whole_file(const char *path, uint8_t **out_buf, size_t *out_len, Err *err) {
    int fd = open(path, O_RDONLY);
    if (fd < 0) return set_err_errno(err, path);
    struct stat st;
    if (fstat(fd, &st) != 0) {
        close(fd);
        return set_err_errno(err, path);
    }
    if (S_ISDIR(st.st_mode)) {
        close(fd);
        errno = EISDIR;
        return set_err_errno(err, path);
    }
    size_t cap = (st.st_size > 0) ? (size_t)st.st_size : 0u;
    uint8_t *buf = (uint8_t *)malloc(cap ? cap : 1u);
    if (!buf) {
        close(fd);
        return set_err(err, "out of memory");
    }
    size_t got = 0;
    while (true) {
        if (got == cap) {
            size_t ncap = cap ? cap * 2u : 4096u;
            uint8_t *nb = (uint8_t *)realloc(buf, ncap);
            if (!nb) {
                free(buf);
                close(fd);
                return set_err(err, "out of memory");
            }
            buf = nb;
            cap = ncap;
        }
        ssize_t r = read(fd, buf + got, cap - got);
        if (r < 0) {
            if (errno == EINTR) continue;
            free(buf);
            close(fd);
            return set_err_errno(err, path);
        }
        if (r == 0) break;
        got += (size_t)r;
    }
    close(fd);
    *out_buf = buf;
    *out_len = got;
    return true;
}

static bool write_all_fd(int fd, const uint8_t *data, size_t len, Err *err) {
    size_t off = 0;
    while (off < len) {
        ssize_t w = write(fd, data + off, len - off);
        if (w < 0) {
            if (errno == EINTR) continue;
            return set_err_errno(err, "write");
        }
        off += (size_t)w;
    }
    return true;
}

static bool path_exists(const char *path) {
    struct stat st;
    return stat(path, &st) == 0;
}

static bool path_is_regular(const char *path) {
    struct stat st;
    return stat(path, &st) == 0 && S_ISREG(st.st_mode);
}

static bool path_is_dir(const char *path) {
    struct stat st;
    return stat(path, &st) == 0 && S_ISDIR(st.st_mode);
}

static void join_path(char *dst, size_t cap, const char *dir, const char *name) {
    snprintf(dst, cap, "%s/%s", dir, name);
}

static bool atomic_write(const char *dir, const char *name, const uint8_t *data, size_t len, Err *err) {
    char path[PATH_MAX];
    join_path(path, sizeof(path), dir, name);
    if (path_exists(path)) {
        uint8_t *existing = NULL;
        size_t ex_len = 0;
        if (!read_whole_file(path, &existing, &ex_len, err)) return false;
        bool ok = (ex_len == len) && (len == 0 || memcmp(existing, data, len) == 0);
        free(existing);
        if (!ok) return set_err_fmt_s(err, "mismatched ", name);
        return true;
    }
    char tmp[PATH_MAX];
    snprintf(tmp, sizeof(tmp), "%s/.%s.writing", dir, name);
    int fd = open(tmp, O_WRONLY | O_CREAT | O_EXCL, 0666);
    if (fd < 0) return set_err_errno(err, tmp);
    if (!write_all_fd(fd, data, len, err)) {
        close(fd);
        return false;
    }
    if (fsync(fd) != 0) {
        close(fd);
        return set_err_errno(err, tmp);
    }
    if (close(fd) != 0) return set_err_errno(err, tmp);
    if (rename(tmp, path) != 0) return set_err_errno(err, path);
    return true;
}

static bool checked_file(const char *dir, const char *name, const uint8_t *data, size_t len, bool check, Err *err) {
    if (check) {
        char path[PATH_MAX];
        join_path(path, sizeof(path), dir, name);
        if (!path_is_regular(path)) return set_err_fmt_s(err, "missing ", name);
    }
    return atomic_write(dir, name, data, len, err);
}

/* =========================================================================
 * 4. Reference-Counted Guest Value Heap (Zero Leaks Over 123M+ Steps)
 * ========================================================================= */

typedef enum {
    V_UNIT  = 0,
    V_BIT   = 1,
    V_INT   = 2,
    V_BYTES = 3,
    V_STR   = 4,
    V_TUPLE = 5,
    V_SUM   = 6,
    V_LIST  = 7,
    V_MAP   = 8,
} ValKind;

typedef struct Item {
    uint64_t origin;
    int64_t  i;
    void    *ptr;
    uint32_t kind;
    uint32_t sum_tag;
} Item;

typedef struct RcBuf {
    uint64_t rc;
    size_t   len;
    uint8_t  data[];
} RcBuf;

typedef struct RcTuple {
    uint64_t rc;
    size_t   len;
    Item     items[];
} RcTuple;

typedef struct RcSum {
    uint64_t      rc;
    struct RcSum *next_free;
    Item          payload;
} RcSum;

typedef struct RcChunk {
    uint64_t        rc;
    struct RcChunk *next_free;
    uint16_t        len;
    Item            items[256];
} RcChunk;

typedef struct RcSeq {
    uint64_t  rc;
    size_t    n_chunks;
    RcChunk **chunks;
} RcSeq;

typedef struct MapNode {
    uint64_t        rc;
    struct MapNode *next_free;
    uint32_t        height;
    size_t          size;
    struct MapNode *left;
    struct MapNode *right;
    Item            key;
    Item            val;
} MapNode;

/* Capped freelists eliminate malloc/free churn on hot ops while bounding RSS */
static RcSum   *g_free_sums   = NULL;
static size_t   g_n_free_sums = 0;
static MapNode *g_free_maps   = NULL;
static size_t   g_n_free_maps = 0;
static RcChunk *g_free_chunks = NULL;
static size_t   g_n_free_chunks = 0;

static void item_drop(Item v);

static inline Item item_clone(Item v) {
    if (v.ptr) {
        switch (v.kind) {
            case V_BYTES:
            case V_STR:   ((RcBuf *)v.ptr)->rc++; break;
            case V_TUPLE: ((RcTuple *)v.ptr)->rc++; break;
            case V_SUM:   ((RcSum *)v.ptr)->rc++; break;
            case V_LIST:  ((RcSeq *)v.ptr)->rc++; break;
            case V_MAP:   ((MapNode *)v.ptr)->rc++; break;
            default: break;
        }
    }
    return v;
}

static void chunk_drop(RcChunk *c) {
    if (!c || --c->rc > 0) return;
    for (uint16_t i = 0; i < c->len; i++) item_drop(c->items[i]);
    if (g_n_free_chunks < 256) {
        c->next_free = g_free_chunks;
        g_free_chunks = c;
        g_n_free_chunks++;
    } else {
        free(c);
    }
}

static void seq_drop(RcSeq *s) {
    if (!s || --s->rc > 0) return;
    for (size_t i = 0; i < s->n_chunks; i++) chunk_drop(s->chunks[i]);
    free(s->chunks);
    free(s);
}

static void map_drop(MapNode *m) {
    while (m) {
        if (--m->rc > 0) return;
        MapNode *l = m->left;
        MapNode *r = m->right;
        item_drop(m->key);
        item_drop(m->val);
        if (g_n_free_maps < 4096) {
            m->next_free = g_free_maps;
            g_free_maps = m;
            g_n_free_maps++;
        } else {
            free(m);
        }
        if (l && r) {
            map_drop(l);
            m = r;
        } else {
            m = l ? l : r;
        }
    }
}

static void item_drop(Item v) {
    if (!v.ptr) return;
    switch (v.kind) {
        case V_BYTES:
        case V_STR: {
            RcBuf *b = (RcBuf *)v.ptr;
            if (--b->rc == 0) free(b);
            break;
        }
        case V_TUPLE: {
            RcTuple *t = (RcTuple *)v.ptr;
            if (--t->rc == 0) {
                for (size_t i = 0; i < t->len; i++) item_drop(t->items[i]);
                free(t);
            }
            break;
        }
        case V_SUM: {
            RcSum *s = (RcSum *)v.ptr;
            if (--s->rc == 0) {
                Item pay = s->payload;
                if (g_n_free_sums < 4096) {
                    s->next_free = g_free_sums;
                    g_free_sums = s;
                    g_n_free_sums++;
                } else {
                    free(s);
                }
                item_drop(pay);
            }
            break;
        }
        case V_LIST:
            seq_drop((RcSeq *)v.ptr);
            break;
        case V_MAP:
            map_drop((MapNode *)v.ptr);
            break;
        default:
            break;
    }
}

static RcBuf *rcbuf_new(const uint8_t *src, size_t len) {
    RcBuf *b = (RcBuf *)malloc(sizeof(RcBuf) + (len ? len : 1u));
    if (!b) abort();
    b->rc = 1;
    b->len = len;
    if (len > 0 && src) memcpy(b->data, src, len);
    return b;
}

static inline Item make_unit(uint64_t row) {
    Item v = {row, 0, NULL, V_UNIT, 0};
    return v;
}

static inline Item make_bit(bool b, uint64_t row) {
    Item v = {row, b ? 1 : 0, NULL, V_BIT, 0};
    return v;
}

static inline Item make_int(int64_t n, uint64_t row) {
    Item v = {row, n, NULL, V_INT, 0};
    return v;
}

static inline Item make_sum(uint32_t tag, Item payload_owned, uint64_t row) {
    RcSum *s;
    if (g_free_sums) {
        s = g_free_sums;
        g_free_sums = s->next_free;
        g_n_free_sums--;
    } else {
        s = (RcSum *)malloc(sizeof(RcSum));
        if (!s) abort();
    }
    s->rc = 1;
    s->next_free = NULL;
    s->payload = payload_owned;
    Item v = {row, 0, s, V_SUM, tag};
    return v;
}

static inline Item make_opt_none(uint64_t row) {
    return make_sum(0, make_unit(0), row);
}

static inline Item make_opt_some(Item inner_owned, uint64_t row) {
    return make_sum(1, inner_owned, row);
}

/* 256-way persistent Seq operations */
static RcChunk *chunk_alloc(void) {
    RcChunk *c;
    if (g_free_chunks) {
        c = g_free_chunks;
        g_free_chunks = c->next_free;
        g_n_free_chunks--;
    } else {
        c = (RcChunk *)malloc(sizeof(RcChunk));
        if (!c) abort();
    }
    c->rc = 1;
    c->next_free = NULL;
    c->len = 0;
    return c;
}

static inline size_t seq_len(const RcSeq *s) {
    if (!s || s->n_chunks == 0) return 0;
    return (s->n_chunks - 1u) * 256u + (size_t)s->chunks[s->n_chunks - 1u]->len;
}

static inline const Item *seq_get(const RcSeq *s, size_t idx) {
    if (!s) return NULL;
    size_t ci = idx >> 8;
    size_t oi = idx & 255u;
    if (ci >= s->n_chunks) return NULL;
    const RcChunk *c = s->chunks[ci];
    if (oi >= c->len) return NULL;
    return &c->items[oi];
}

static RcSeq *seq_push(const RcSeq *old, Item elem_borrowed) {
    if (!old || old->n_chunks == 0) {
        RcChunk *c = chunk_alloc();
        c->len = 1;
        c->items[0] = item_clone(elem_borrowed);
        RcSeq *ns = (RcSeq *)malloc(sizeof(RcSeq));
        ns->rc = 1;
        ns->n_chunks = 1;
        ns->chunks = (RcChunk **)malloc(sizeof(RcChunk *));
        ns->chunks[0] = c;
        return ns;
    }
    RcChunk *last = old->chunks[old->n_chunks - 1u];
    if (last->len == 256u) {
        size_t nc = old->n_chunks + 1u;
        RcSeq *ns = (RcSeq *)malloc(sizeof(RcSeq));
        ns->rc = 1;
        ns->n_chunks = nc;
        ns->chunks = (RcChunk **)malloc(nc * sizeof(RcChunk *));
        for (size_t i = 0; i < old->n_chunks; i++) {
            old->chunks[i]->rc++;
            ns->chunks[i] = old->chunks[i];
        }
        RcChunk *c = chunk_alloc();
        c->len = 1;
        c->items[0] = item_clone(elem_borrowed);
        ns->chunks[nc - 1u] = c;
        return ns;
    } else {
        size_t nc = old->n_chunks;
        RcSeq *ns = (RcSeq *)malloc(sizeof(RcSeq));
        ns->rc = 1;
        ns->n_chunks = nc;
        ns->chunks = (RcChunk **)malloc(nc * sizeof(RcChunk *));
        for (size_t i = 0; i + 1u < nc; i++) {
            old->chunks[i]->rc++;
            ns->chunks[i] = old->chunks[i];
        }
        RcChunk *c = chunk_alloc();
        c->len = last->len + 1u;
        for (uint16_t j = 0; j < last->len; j++) c->items[j] = item_clone(last->items[j]);
        c->items[last->len] = item_clone(elem_borrowed);
        ns->chunks[nc - 1u] = c;
        return ns;
    }
}

static RcSeq *seq_from_slice(const Item *xs, size_t n) {
    if (n == 0) return NULL;
    size_t nc = (n + 255u) >> 8;
    RcSeq *s = (RcSeq *)malloc(sizeof(RcSeq));
    s->rc = 1;
    s->n_chunks = nc;
    s->chunks = (RcChunk **)malloc(nc * sizeof(RcChunk *));
    for (size_t ci = 0; ci < nc; ci++) {
        RcChunk *c = chunk_alloc();
        size_t base = ci << 8;
        size_t cnt = (n - base > 256u) ? 256u : (n - base);
        c->len = (uint16_t)cnt;
        for (size_t j = 0; j < cnt; j++) c->items[j] = item_clone(xs[base + j]);
        s->chunks[ci] = c;
    }
    return s;
}

static RcSeq *seq_put(const RcSeq *old, size_t idx, Item val_borrowed) {
    size_t ci = idx >> 8;
    size_t oi = idx & 255u;
    size_t nc = old->n_chunks;
    RcSeq *ns = (RcSeq *)malloc(sizeof(RcSeq));
    ns->rc = 1;
    ns->n_chunks = nc;
    ns->chunks = (RcChunk **)malloc(nc * sizeof(RcChunk *));
    for (size_t i = 0; i < nc; i++) {
        if (i != ci) {
            old->chunks[i]->rc++;
            ns->chunks[i] = old->chunks[i];
        } else {
            const RcChunk *src = old->chunks[ci];
            RcChunk *c = chunk_alloc();
            c->len = src->len;
            for (uint16_t j = 0; j < src->len; j++) {
                c->items[j] = (j == oi) ? item_clone(val_borrowed) : item_clone(src->items[j]);
            }
            ns->chunks[ci] = c;
        }
    }
    return ns;
}

/* Total order on Item (comparing Value only, never origin!) */
static int item_cmp(Item a, Item b);

static int map_cmp_trees(const MapNode *a, const MapNode *b) {
    if (a == b) return 0;
    const MapNode *sa[64], *sb[64];
    int ta = 0, tb = 0;
    const MapNode *ca = a, *cb = b;
    while (ca) { sa[ta++] = ca; ca = ca->left; }
    while (cb) { sb[tb++] = cb; cb = cb->left; }
    while (ta > 0 && tb > 0) {
        const MapNode *na = sa[--ta];
        const MapNode *nb = sb[--tb];
        int ck = item_cmp(na->key, nb->key);
        if (ck != 0) return ck;
        int cv = item_cmp(na->val, nb->val);
        if (cv != 0) return cv;
        ca = na->right;
        while (ca) { sa[ta++] = ca; ca = ca->left; }
        cb = nb->right;
        while (cb) { sb[tb++] = cb; cb = cb->left; }
    }
    return (ta > 0) ? 1 : (tb > 0 ? -1 : 0);
}

static int item_cmp(Item a, Item b) {
    if (a.kind != b.kind) return (a.kind < b.kind) ? -1 : 1;
    switch (a.kind) {
        case V_UNIT:
            return 0;
        case V_BIT:
        case V_INT:
            return (a.i < b.i) ? -1 : (a.i > b.i ? 1 : 0);
        case V_BYTES:
        case V_STR: {
            const RcBuf *ba = (const RcBuf *)a.ptr;
            const RcBuf *bb = (const RcBuf *)b.ptr;
            if (ba == bb) return 0;
            size_t mn = (ba->len < bb->len) ? ba->len : bb->len;
            int c = mn ? memcmp(ba->data, bb->data, mn) : 0;
            if (c != 0) return (c < 0) ? -1 : 1;
            return (ba->len < bb->len) ? -1 : (ba->len > bb->len ? 1 : 0);
        }
        case V_TUPLE: {
            const RcTuple *ta = (const RcTuple *)a.ptr;
            const RcTuple *tb = (const RcTuple *)b.ptr;
            if (ta == tb) return 0;
            size_t mn = (ta->len < tb->len) ? ta->len : tb->len;
            for (size_t i = 0; i < mn; i++) {
                int c = item_cmp(ta->items[i], tb->items[i]);
                if (c != 0) return c;
            }
            return (ta->len < tb->len) ? -1 : (ta->len > tb->len ? 1 : 0);
        }
        case V_SUM: {
            if (a.sum_tag != b.sum_tag) return (a.sum_tag < b.sum_tag) ? -1 : 1;
            return item_cmp(((const RcSum *)a.ptr)->payload, ((const RcSum *)b.ptr)->payload);
        }
        case V_LIST: {
            const RcSeq *sa = (const RcSeq *)a.ptr;
            const RcSeq *sb = (const RcSeq *)b.ptr;
            if (sa == sb) return 0;
            size_t la = seq_len(sa), lb = seq_len(sb);
            size_t mn = (la < lb) ? la : lb;
            for (size_t i = 0; i < mn; i++) {
                int c = item_cmp(sa->chunks[i >> 8]->items[i & 255u],
                                 sb->chunks[i >> 8]->items[i & 255u]);
                if (c != 0) return c;
            }
            return (la < lb) ? -1 : (la > lb ? 1 : 0);
        }
        case V_MAP:
            return map_cmp_trees((const MapNode *)a.ptr, (const MapNode *)b.ptr);
        default:
            return 0;
    }
}

/* Persistent Path-Copying AVL Tree for V_MAP */
static inline uint32_t map_h(const MapNode *n) { return n ? n->height : 0u; }
static inline size_t   map_sz(const MapNode *n) { return n ? n->size : 0u; }
static inline MapNode *map_ret(MapNode *n) { if (n) n->rc++; return n; }

static MapNode *map_mk(Item key_owned, Item val_owned, MapNode *left_owned, MapNode *right_owned) {
    MapNode *m;
    if (g_free_maps) {
        m = g_free_maps;
        g_free_maps = m->next_free;
        g_n_free_maps--;
    } else {
        m = (MapNode *)malloc(sizeof(MapNode));
        if (!m) abort();
    }
    uint32_t hl = map_h(left_owned), hr = map_h(right_owned);
    m->rc = 1;
    m->next_free = NULL;
    m->height = 1u + (hl > hr ? hl : hr);
    m->size = 1u + map_sz(left_owned) + map_sz(right_owned);
    m->left = left_owned;
    m->right = right_owned;
    m->key = key_owned;
    m->val = val_owned;
    return m;
}

static MapNode *map_rot_right(Item k, Item v, MapNode *l, MapNode *r) {
    /* l is owned (rc >= 1); create new right child and new root */
    MapNode *nr = map_mk(k, v, map_ret(l->right), r);
    MapNode *top = map_mk(item_clone(l->key), item_clone(l->val), map_ret(l->left), nr);
    map_drop(l);
    return top;
}

static MapNode *map_rot_left(Item k, Item v, MapNode *l, MapNode *r) {
    MapNode *nl = map_mk(k, v, l, map_ret(r->left));
    MapNode *top = map_mk(item_clone(r->key), item_clone(r->val), nl, map_ret(r->right));
    map_drop(r);
    return top;
}

static MapNode *map_balance(Item k_owned, Item v_owned, MapNode *l_owned, MapNode *r_owned) {
    int bf = (int)map_h(l_owned) - (int)map_h(r_owned);
    if (bf > 1) {
        if (map_h(l_owned->left) < map_h(l_owned->right)) {
            MapNode *nl = map_rot_left(item_clone(l_owned->key), item_clone(l_owned->val),
                                       map_ret(l_owned->left), map_ret(l_owned->right));
            map_drop(l_owned);
            l_owned = nl;
        }
        return map_rot_right(k_owned, v_owned, l_owned, r_owned);
    }
    if (bf < -1) {
        if (map_h(r_owned->right) < map_h(r_owned->left)) {
            MapNode *nr = map_rot_right(item_clone(r_owned->key), item_clone(r_owned->val),
                                        map_ret(r_owned->left), map_ret(r_owned->right));
            map_drop(r_owned);
            r_owned = nr;
        }
        return map_rot_left(k_owned, v_owned, l_owned, r_owned);
    }
    return map_mk(k_owned, v_owned, l_owned, r_owned);
}

static const Item *map_find(const MapNode *root, Item key) {
    const MapNode *cur = root;
    while (cur) {
        int c = item_cmp(key, cur->key);
        if (c == 0) return &cur->val;
        cur = (c < 0) ? cur->left : cur->right;
    }
    return NULL;
}

static MapNode *map_insert(MapNode *root, Item key_borrowed, Item val_borrowed) {
    if (!root) {
        return map_mk(item_clone(key_borrowed), item_clone(val_borrowed), NULL, NULL);
    }
    int c = item_cmp(key_borrowed, root->key);
    if (c == 0) {
        /* Matches Rust BTreeMap::insert: existing key (and its origin!) is preserved */
        return map_mk(item_clone(root->key), item_clone(val_borrowed),
                      map_ret(root->left), map_ret(root->right));
    }
    if (c < 0) {
        MapNode *nl = map_insert(root->left, key_borrowed, val_borrowed);
        return map_balance(item_clone(root->key), item_clone(root->val), nl, map_ret(root->right));
    } else {
        MapNode *nr = map_insert(root->right, key_borrowed, val_borrowed);
        return map_balance(item_clone(root->key), item_clone(root->val), map_ret(root->left), nr);
    }
}

static MapNode *map_extract_min(MapNode *n, Item *out_k, Item *out_v) {
    if (!n->left) {
        *out_k = item_clone(n->key);
        *out_v = item_clone(n->val);
        return map_ret(n->right);
    }
    MapNode *nl = map_extract_min(n->left, out_k, out_v);
    return map_balance(item_clone(n->key), item_clone(n->val), nl, map_ret(n->right));
}

static MapNode *map_remove(MapNode *root, Item key_borrowed) {
    if (!root) return NULL;
    int c = item_cmp(key_borrowed, root->key);
    if (c < 0) {
        MapNode *nl = map_remove(root->left, key_borrowed);
        return map_balance(item_clone(root->key), item_clone(root->val), nl, map_ret(root->right));
    }
    if (c > 0) {
        MapNode *nr = map_remove(root->right, key_borrowed);
        return map_balance(item_clone(root->key), item_clone(root->val), map_ret(root->left), nr);
    }
    if (!root->left) return map_ret(root->right);
    if (!root->right) return map_ret(root->left);
    Item sk, sv;
    MapNode *nr = map_extract_min(root->right, &sk, &sv);
    return map_balance(sk, sv, map_ret(root->left), nr);
}

static void map_collect_keys(const MapNode *n, Item *dst, size_t *idx) {
    if (!n) return;
    map_collect_keys(n->left, dst, idx);
    dst[(*idx)++] = n->key;
    map_collect_keys(n->right, dst, idx);
}

static RcSeq *map_keys_seq(const MapNode *root) {
    size_t n = map_sz(root);
    if (n == 0) return NULL;
    Item *tmp = (Item *)malloc(n * sizeof(Item));
    if (!tmp) abort();
    size_t idx = 0;
    map_collect_keys(root, tmp, &idx);
    RcSeq *seq = seq_from_slice(tmp, n);
    free(tmp);
    return seq;
}

/* =========================================================================
 * 5. Streaming Volume Journal (500,000 Rows/Volume + Direct ASCII + zstd)
 * ========================================================================= */

#define JOURNAL_LIMIT 500000ULL

typedef enum {
    MODE_NEW = 0,
    MODE_CHECK = 1,
    MODE_RESUME = 2,
} JournalMode;

typedef struct Journal {
    char        trace_dir[PATH_MAX];
    JournalMode mode;
    bool        compressed;
    uint8_t    *buf;
    size_t      len;
    size_t      cap;
    uint64_t    rows;
    size_t      parts;
} Journal;

static const char DEC_PAIRS[201] =
    "0001020304050607080910111213141516171819"
    "2021222324252627282930313233343536373839"
    "4041424344454647484950515253545556575859"
    "6061626364656667686970717273747576777879"
    "8081828384858687888990919293949596979899";

static inline void j_reserve(Journal *j, size_t extra) {
    if (__builtin_expect(j->len + extra > j->cap, 0)) {
        size_t ncap = j->cap ? j->cap * 2u : (32u * 1024u * 1024u);
        while (ncap < j->len + extra) ncap *= 2u;
        uint8_t *nb = (uint8_t *)realloc(j->buf, ncap);
        if (!nb) abort();
        j->buf = nb;
        j->cap = ncap;
    }
}

static inline uint8_t *put_u64_raw(uint8_t *p, uint64_t v) {
    uint8_t tmp[24];
    int n = 0;
    while (v >= 100ULL) {
        unsigned r = (unsigned)(v % 100ULL) * 2u;
        v /= 100ULL;
        tmp[n++] = (uint8_t)DEC_PAIRS[r + 1];
        tmp[n++] = (uint8_t)DEC_PAIRS[r];
    }
    if (v >= 10ULL) {
        unsigned r = (unsigned)v * 2u;
        tmp[n++] = (uint8_t)DEC_PAIRS[r + 1];
        tmp[n++] = (uint8_t)DEC_PAIRS[r];
    } else {
        tmp[n++] = (uint8_t)('0' + v);
    }
    while (n > 0) *p++ = tmp[--n];
    return p;
}

static inline uint8_t *put_i64_raw(uint8_t *p, int64_t x) {
    if (x < 0) {
        *p++ = '-';
        uint64_t u = (uint64_t)(~(uint64_t)x) + 1ULL;
        return put_u64_raw(p, u);
    }
    return put_u64_raw(p, (uint64_t)x);
}

static inline uint8_t *put_cstr(uint8_t *p, const char *s) {
    while (*s) *p++ = (uint8_t)*s++;
    return p;
}

static inline uint8_t *put_item_raw(uint8_t *p, Item v) {
    switch (v.kind) {
        case V_UNIT:
            *p++ = '('; *p++ = ')';
            return p;
        case V_BIT:
            if (v.i) { memcpy(p, "true", 4); return p + 4; }
            else     { memcpy(p, "false", 5); return p + 5; }
        case V_INT:
            return put_i64_raw(p, v.i);
        case V_BYTES:
            *p++ = 'X';
            p = put_u64_raw(p, ((const RcBuf *)v.ptr)->len);
            *p++ = '@';
            return put_u64_raw(p, v.origin);
        case V_STR:
            *p++ = 'S';
            p = put_u64_raw(p, ((const RcBuf *)v.ptr)->len);
            *p++ = '@';
            return put_u64_raw(p, v.origin);
        case V_TUPLE:
            *p++ = 'T';
            p = put_u64_raw(p, ((const RcTuple *)v.ptr)->len);
            *p++ = '@';
            return put_u64_raw(p, v.origin);
        case V_SUM:
            memcpy(p, "tag", 3);
            p = put_u64_raw(p + 3, v.sum_tag);
            *p++ = '@';
            return put_u64_raw(p, v.origin);
        case V_LIST:
            *p++ = 'L';
            p = put_u64_raw(p, seq_len((const RcSeq *)v.ptr));
            *p++ = '@';
            return put_u64_raw(p, v.origin);
        case V_MAP:
            *p++ = 'M';
            p = put_u64_raw(p, map_sz((const MapNode *)v.ptr));
            *p++ = '@';
            return put_u64_raw(p, v.origin);
        default:
            return p;
    }
}

static int cmp_cstr_ptr(const void *a, const void *b) {
    return strcmp(*(const char *const *)a, *(const char *const *)b);
}

static bool journal_require_prefix(const char *root, bool compressed, Err *err) {
    char tdir[PATH_MAX];
    join_path(tdir, sizeof(tdir), root, "trace");
    struct stat st;
    if (lstat(tdir, &st) != 0) return set_err_errno(err, tdir);
    if (!S_ISDIR(st.st_mode)) return set_err(err, "invalid trace directory");

    DIR *d = opendir(tdir);
    if (!d) return set_err_errno(err, tdir);
    char **files = NULL;
    size_t n_files = 0, cap_files = 0;
    struct dirent *ent;
    while ((ent = readdir(d)) != NULL) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) continue;
        char epath[PATH_MAX];
        join_path(epath, sizeof(epath), tdir, ent->d_name);
        struct stat est;
        if (lstat(epath, &est) != 0 || !S_ISREG(est.st_mode)) {
            closedir(d);
            for (size_t i = 0; i < n_files; i++) free(files[i]);
            free(files);
            return set_err(err, "expected regular trace files");
        }
        if (strcmp(ent->d_name, "partial") != 0) {
            if (n_files == cap_files) {
                cap_files = cap_files ? cap_files * 2u : 16u;
                files = (char **)realloc(files, cap_files * sizeof(char *));
            }
            files[n_files++] = strdup(ent->d_name);
        }
    }
    closedir(d);
    if (n_files > 1) qsort(files, n_files, sizeof(char *), cmp_cstr_ptr);

    bool ok = true;
    for (size_t i = 0; i < n_files; i++) {
        char want[64];
        snprintf(want, sizeof(want), "%06zu.txt%s", i + 1u, compressed ? ".zst" : "");
        if (strcmp(files[i], want) != 0) {
            ok = false;
            break;
        }
    }
    for (size_t i = 0; i < n_files; i++) free(files[i]);
    free(files);
    if (!ok) return set_err(err, "missing or unexpected sealed trace volume");
    return true;
}

static bool journal_open(Journal *j, const char *root, JournalMode mode, bool compressed, Err *err) {
    memset(j, 0, sizeof(*j));
    join_path(j->trace_dir, sizeof(j->trace_dir), root, "trace");
    j->mode = mode;
    j->compressed = compressed;
    if (mode == MODE_NEW) {
        if (mkdir(j->trace_dir, 0777) != 0) return set_err_errno(err, j->trace_dir);
    } else if (!path_is_dir(j->trace_dir)) {
        return set_err(err, "missing trace directory");
    }
    return true;
}

static void journal_destroy(Journal *j) {
    free(j->buf);
    j->buf = NULL;
    j->len = j->cap = 0;
}

static bool zstd_compare_file(const char *path, const uint8_t *expected, size_t exp_len, bool *matches, Err *err) {
    int pipefd[2];
    if (pipe(pipefd) != 0) return set_err_errno(err, "pipe");
    pid_t pid = fork();
    if (pid < 0) {
        close(pipefd[0]);
        close(pipefd[1]);
        return set_err_errno(err, "fork");
    }
    if (pid == 0) {
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[1]);
        char *const argv[] = {"zstd", "-qdc", "--", (char *)path, NULL};
        execvp("zstd", argv);
        _exit(127);
    }
    close(pipefd[1]);

    size_t max_read = exp_len + 1u;
    uint8_t *out = (uint8_t *)malloc(max_read);
    if (!out) {
        close(pipefd[0]);
        waitpid(pid, NULL, 0);
        return set_err(err, "out of memory");
    }
    size_t got = 0;
    while (got < max_read) {
        ssize_t r = read(pipefd[0], out + got, max_read - got);
        if (r < 0) {
            if (errno == EINTR) continue;
            free(out);
            close(pipefd[0]);
            waitpid(pid, NULL, 0);
            return set_err_errno(err, "read zstd");
        }
        if (r == 0) break;
        got += (size_t)r;
    }
    /* Drain remaining pipe bytes so child never gets SIGPIPE if longer */
    uint8_t drain[4096];
    while (read(pipefd[0], drain, sizeof(drain)) > 0) {}
    close(pipefd[0]);

    int status = 0;
    while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {}
    bool ok_exit = WIFEXITED(status) && WEXITSTATUS(status) == 0;
    *matches = ok_exit && (got == exp_len) && (exp_len == 0 || memcmp(out, expected, exp_len) == 0);
    free(out);
    return true;
}

static bool zstd_compress_to_fd(int out_fd, const uint8_t *buf, size_t len, Err *err) {
    int pipefd[2];
    if (pipe(pipefd) != 0) return set_err_errno(err, "pipe");
    pid_t pid = fork();
    if (pid < 0) {
        close(pipefd[0]);
        close(pipefd[1]);
        return set_err_errno(err, "fork");
    }
    if (pid == 0) {
        close(pipefd[1]);
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);
        dup2(out_fd, STDOUT_FILENO);
        close(out_fd);
        char *const argv[] = {"zstd", "-q", "-1", "-c", NULL};
        execvp("zstd", argv);
        _exit(127);
    }
    close(pipefd[0]);

    bool write_ok = true;
    int saved_errno = 0;
    size_t off = 0;
    while (off < len) {
        ssize_t w = write(pipefd[1], buf + off, len - off);
        if (w < 0) {
            if (errno == EINTR) continue;
            write_ok = false;
            saved_errno = errno;
            break;
        }
        off += (size_t)w;
    }
    close(pipefd[1]);

    int status = 0;
    while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {}
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        return set_err(err, "zstd failed");
    }
    if (!write_ok) {
        errno = saved_errno;
        return set_err_errno(err, "zstd write");
    }
    return true;
}

static bool journal_seal(Journal *j, Err *err) {
    if (j->len == 0) return true;
    j->parts += 1u;
    char path[PATH_MAX];
    snprintf(path, sizeof(path), "%s/%06zu.txt%s", j->trace_dir, j->parts, j->compressed ? ".zst" : "");

    if (j->mode == MODE_CHECK || path_exists(path)) {
        bool matches = false;
        if (j->compressed) {
            if (!zstd_compare_file(path, j->buf, j->len, &matches, err)) return false;
        } else {
            uint8_t *raw = NULL;
            size_t rlen = 0;
            if (!read_whole_file(path, &raw, &rlen, err)) return false;
            matches = (rlen == j->len) && (memcmp(raw, j->buf, j->len) == 0);
            free(raw);
        }
        if (!matches) {
            return set_err_fmt_u64(err, "replay mismatch in volume ", (uint64_t)j->parts);
        }
    } else {
        char temp[PATH_MAX];
        join_path(temp, sizeof(temp), j->trace_dir, "partial");
        int fd = open(temp, O_WRONLY | O_CREAT | O_EXCL, 0666);
        if (fd < 0) return set_err_errno(err, temp);
        if (j->compressed) {
            if (!zstd_compress_to_fd(fd, j->buf, j->len, err)) {
                close(fd);
                return false;
            }
        } else {
            if (!write_all_fd(fd, j->buf, j->len, err)) {
                close(fd);
                return false;
            }
        }
        if (fsync(fd) != 0) {
            close(fd);
            return set_err_errno(err, temp);
        }
        if (close(fd) != 0) return set_err_errno(err, temp);
        if (rename(temp, path) != 0) return set_err_errno(err, path);
    }

    j->len = 0;
    if (j->parts % 50u == 0u) {
        fprintf(stderr, "%llu rows, %zu volumes\n", (unsigned long long)j->rows, j->parts);
    }
    return true;
}

static inline bool journal_commit_line(Journal *j, uint8_t *end_ptr, Err *err) {
    *end_ptr++ = '\n';
    j->len = (size_t)(end_ptr - j->buf);
    if (__builtin_expect(j->rows % JOURNAL_LIMIT == 0ULL, 0)) {
        return journal_seal(j, err);
    }
    return true;
}

static inline uint8_t *journal_begin_line(Journal *j, size_t max_line_bytes) {
    j_reserve(j, max_line_bytes + 32u);
    j->rows += 1ULL;
    uint8_t *p = j->buf + j->len;
    p = put_u64_raw(p, j->rows);
    *p++ = ' ';
    return p;
}

static bool journal_finish(Journal *j, Err *err) {
    if (!journal_seal(j, err)) return false;
    DIR *d = opendir(j->trace_dir);
    if (!d) return set_err_errno(err, j->trace_dir);
    size_t count = 0;
    struct dirent *ent;
    while ((ent = readdir(d)) != NULL) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) continue;
        count++;
    }
    closedir(d);
    if (count != j->parts) {
        return set_err(err, "unexpected volume or incomplete tail");
    }
    return true;
}

/* =========================================================================
 * 6. Native C Marshaling of Pure BAIFAI DecodedModule
 * ========================================================================= */

typedef struct CArg {
    uint8_t tag; /* 0=Unit, 1=Bit(false), 2=Bit(true), 3=Int, 4=Param, 5=Result, 6=Slot, 7=Reg */
    int64_t val;
} CArg;

typedef struct CEdge {
    uint32_t to;
    uint32_t n_args;
    CArg    *args;
} CEdge;

typedef struct CIns {
    uint64_t    pc;
    uint32_t    dst;
    uint8_t     code;
    bool        same_scc;
    bool        bad_scc;
    int32_t     resolved_target; /* pre-resolved node index for code == 96, -1 if missing */
    size_t      x;
    size_t      y;
    uint32_t    n_args;
    const char *op_str;
    CArg       *args;
} CIns;

typedef struct CBlock {
    uint64_t pc;
    uint64_t end;
    uint32_t arity;
    uint8_t  term;
    bool     header;
    bool     has_inv;
    bool     has_dec;
    CArg     inv;
    CArg     dec;
    CArg     arg;
    uint32_t n_ops;
    CIns    *ops;
    uint32_t n_edges;
    CEdge   *edges;
    uint8_t *is_back_pred; /* length = region->n_blocks if header, else NULL */
} CBlock;

typedef struct CRegion {
    bool     present;
    uint32_t n_blocks;
    uint32_t n_regs;
    CBlock  *blocks;
} CRegion;

typedef struct CNode {
    uint8_t  id[32];
    uint64_t pc;
    uint8_t  effects;
    bool     compile_signature;
    bool     test;
    uint32_t n_params;
    uint8_t *params;
    uint32_t n_group;
    uint8_t (*group)[32];
    CRegion  regions[4]; /* 0=dec, 1=pre, 2=post, 3=body */
} CNode;

typedef struct CAlias {
    char   *name;
    int32_t node_idx;
} CAlias;

typedef struct CModule {
    uint16_t flags;
    size_t   n_strings;
    RcBuf  **strings;
    size_t   n_blobs;
    RcBuf  **blobs;
    size_t   n_nodes;
    CNode   *nodes;
    size_t   n_aliases;
    CAlias  *aliases;
    char    *listing;
    size_t   listing_len;
} CModule;

static const char *OP_NAMES[128] = {
    [1] = "const_str", [2] = "const_bytes", [3] = "copy",
    [16] = "add", [17] = "sub", [18] = "mul", [19] = "div", [20] = "mod", [21] = "neg",
    [22] = "wadd", [23] = "wsub", [24] = "wmul",
    [25] = "and_bits", [26] = "or_bits", [27] = "xor", [28] = "shl", [29] = "shr", [30] = "ushr",
    [32] = "eq", [33] = "ne", [34] = "lt", [35] = "le", [36] = "gt", [37] = "ge",
    [38] = "not", [39] = "and", [40] = "or", [41] = "sel",
    [48] = "tup", [49] = "proj", [50] = "inj",
    [64] = "str_len", [65] = "bytes_len", [66] = "str_concat", [67] = "bytes_concat",
    [68] = "str_slice", [69] = "bytes_slice", [70] = "byte_at",
    [71] = "str_to_bytes", [72] = "bytes_to_str",
    [80] = "list_new", [81] = "list_of", [82] = "list_len", [83] = "list_push",
    [84] = "list_get", [85] = "list_set",
    [86] = "map_new", [87] = "map_len", [88] = "map_get", [89] = "map_put",
    [90] = "map_del", [91] = "map_keys",
    [96] = "call",
    [112] = "emit", [113] = "clock", [114] = "rand", [115] = "fs_read", [116] = "net",
    [120] = "assert", [127] = "hole",
};

static const char *REGION_NAMES[4] = {"dec", "pre", "post", "body"};
static const char *TERM_NAMES[5]   = {"ret", "jmp", "br", "match", "trap"};

static inline CArg marshal_arg(ktr_val_t ka) {
    CArg a;
    a.tag = (uint8_t)kv_tup(ka, 0).i;
    a.val = kv_tup(ka, 1).i;
    return a;
}

static int32_t find_node_idx(const CNode *nodes, size_t n_nodes, const uint8_t id[32]) {
    size_t lo = 0, hi = n_nodes;
    while (lo < hi) {
        size_t mid = lo + ((hi - lo) >> 1);
        int c = memcmp(nodes[mid].id, id, 32);
        if (c == 0) return (int32_t)mid;
        if (c < 0) lo = mid + 1u;
        else hi = mid;
    }
    return -1;
}

static bool group_contains(const CNode *nd, const uint8_t id[32]) {
    for (uint32_t i = 0; i < nd->n_group; i++) {
        if (memcmp(nd->group[i], id, 32) == 0) return true;
    }
    return false;
}

static void marshal_region(
    CRegion *dst, ktr_val_t kr, const CNode *nodes, size_t n_nodes, size_t own_idx
) {
    dst->present = kv_tup(kr, 0).i != 0;
    if (!dst->present) {
        dst->n_blocks = 0;
        dst->n_regs = 0;
        dst->blocks = NULL;
        return;
    }
    ktr_val_t kblks = kv_tup(kr, 1);
    const ktr_val_t *blist = (const ktr_val_t *)kblks.ptr;
    dst->n_blocks = kblks.len;
    dst->n_regs = (uint32_t)kv_tup(kr, 2).i;
    dst->blocks = (CBlock *)calloc(dst->n_blocks, sizeof(CBlock));
    const CNode *own = &nodes[own_idx];

    for (uint32_t bi = 0; bi < dst->n_blocks; bi++) {
        ktr_val_t kb = blist[bi];
        CBlock *b = &dst->blocks[bi];
        b->pc      = (uint64_t)kv_tup(kb, 0).i;
        b->arity   = (uint32_t)kv_tup(kb, 1).i;
        b->header  = kv_tup(kb, 2).i != 0;
        b->has_inv = kv_tup(kb, 3).i != 0;
        b->inv     = marshal_arg(kv_tup(kb, 4));
        b->has_dec = kv_tup(kb, 5).i != 0;
        b->dec     = marshal_arg(kv_tup(kb, 6));

        ktr_val_t kops = kv_tup(kb, 7);
        const ktr_val_t *olist = (const ktr_val_t *)kops.ptr;
        b->n_ops = kops.len;
        b->ops = b->n_ops ? (CIns *)calloc(b->n_ops, sizeof(CIns)) : NULL;
        for (uint32_t oi = 0; oi < b->n_ops; oi++) {
            ktr_val_t ki = olist[oi];
            CIns *ins = &b->ops[oi];
            ins->pc   = (uint64_t)kv_tup(ki, 0).i;
            ins->dst  = (uint32_t)kv_tup(ki, 1).i;
            ins->code = (uint8_t)kv_tup(ki, 2).i;
            ins->x    = (size_t)kv_tup(ki, 3).i;
            ins->y    = (size_t)kv_tup(ki, 4).i;
            ins->op_str = (ins->code < 128 && OP_NAMES[ins->code]) ? OP_NAMES[ins->code] : "invalid";

            ktr_val_t kkey = kv_tup(ki, 5);
            if (ins->code == 96) {
                if (ins->x == 0) {
                    const uint8_t *tid = (const uint8_t *)kkey.ptr;
                    ins->resolved_target = find_node_idx(nodes, n_nodes, tid);
                    ins->same_scc = (memcmp(tid, own->id, 32) == 0) || group_contains(own, tid);
                } else if (ins->x == 1) {
                    ins->resolved_target = (int32_t)own_idx;
                    ins->same_scc = true;
                } else {
                    if (ins->y >= own->n_group) {
                        ins->bad_scc = true;
                        ins->resolved_target = -1;
                    } else {
                        const uint8_t *tid = own->group[ins->y];
                        ins->resolved_target = find_node_idx(nodes, n_nodes, tid);
                        ins->same_scc = true;
                    }
                }
            }

            ktr_val_t kargs = kv_tup(ki, 6);
            const ktr_val_t *alist = (const ktr_val_t *)kargs.ptr;
            ins->n_args = kargs.len;
            ins->args = ins->n_args ? (CArg *)malloc(ins->n_args * sizeof(CArg)) : NULL;
            for (uint32_t ai = 0; ai < ins->n_args; ai++) ins->args[ai] = marshal_arg(alist[ai]);
        }

        b->end  = (uint64_t)kv_tup(kb, 8).i;
        b->term = (uint8_t)kv_tup(kb, 9).i;
        b->arg  = marshal_arg(kv_tup(kb, 10));

        ktr_val_t kedges = kv_tup(kb, 11);
        const ktr_val_t *elist = (const ktr_val_t *)kedges.ptr;
        b->n_edges = kedges.len;
        b->edges = b->n_edges ? (CEdge *)calloc(b->n_edges, sizeof(CEdge)) : NULL;
        for (uint32_t ei = 0; ei < b->n_edges; ei++) {
            ktr_val_t ke = elist[ei];
            b->edges[ei].to = (uint32_t)kv_tup(ke, 0).i;
            ktr_val_t ea = kv_tup(ke, 1);
            const ktr_val_t *ealist = (const ktr_val_t *)ea.ptr;
            b->edges[ei].n_args = ea.len;
            b->edges[ei].args = ea.len ? (CArg *)malloc(ea.len * sizeof(CArg)) : NULL;
            for (uint32_t ai = 0; ai < ea.len; ai++) b->edges[ei].args[ai] = marshal_arg(ealist[ai]);
        }

        if (b->header) {
            b->is_back_pred = (uint8_t *)calloc(dst->n_blocks, 1);
            ktr_val_t kback = kv_tup(kb, 12);
            const ktr_val_t *bklist = (const ktr_val_t *)kback.ptr;
            for (uint32_t ki = 0; ki < kback.len; ki++) {
                uint32_t pred = (uint32_t)bklist[ki].i;
                if (pred < dst->n_blocks) b->is_back_pred[pred] = 1;
            }
        }
    }
}

static bool decode_module_via_baifai(const uint8_t *bin, size_t len, CModule *out, Err *err) {
    memset(out, 0, sizeof(*out));
    if (len > 67108864u) return set_err(err, "file exceeds v2 limit");

    uint8_t payload_sha[32];
    if (len >= 48u) prover_sha256(bin + 48u, len - 48u, payload_sha, NULL);
    else            prover_sha256(bin, 0u, payload_sha, NULL);

    ktr_arena_reset();
    ktr_val_t res = ktr_decode_module(vb_bytes(bin, len), vb_bytes(payload_sha, 32));
    if (res.tag == 0u) {
        ktr_val_t em = kv_pay(res);
        char *s = dup_kv_str(em, NULL);
        ktr_arena_reset();
        set_err(err, s);
        free(s);
        return false;
    }

    ktr_val_t dm = kv_pay(res);
    out->flags = (uint16_t)kv_tup(dm, 0).i;

    ktr_val_t kstrs = kv_tup(dm, 1);
    const ktr_val_t *slist = (const ktr_val_t *)kstrs.ptr;
    out->n_strings = kstrs.len;
    out->strings = out->n_strings ? (RcBuf **)malloc(out->n_strings * sizeof(RcBuf *)) : NULL;
    for (size_t i = 0; i < out->n_strings; i++) {
        out->strings[i] = rcbuf_new((const uint8_t *)slist[i].ptr, slist[i].len);
    }

    ktr_val_t kblobs = kv_tup(dm, 2);
    const ktr_val_t *blist = (const ktr_val_t *)kblobs.ptr;
    out->n_blobs = kblobs.len;
    out->blobs = out->n_blobs ? (RcBuf **)malloc(out->n_blobs * sizeof(RcBuf *)) : NULL;
    for (size_t i = 0; i < out->n_blobs; i++) {
        out->blobs[i] = rcbuf_new((const uint8_t *)blist[i].ptr, blist[i].len);
    }

    ktr_val_t knodes = kv_tup(dm, 3);
    const ktr_val_t *nlist = (const ktr_val_t *)knodes.ptr;
    out->n_nodes = knodes.len;
    out->nodes = out->n_nodes ? (CNode *)calloc(out->n_nodes, sizeof(CNode)) : NULL;

    /* Pass 1: node headers & SCC groups (so call target indices can be pre-resolved in Pass 2) */
    for (size_t i = 0; i < out->n_nodes; i++) {
        ktr_val_t kn = nlist[i];
        CNode *nd = &out->nodes[i];
        memcpy(nd->id, kv_tup(kn, 0).ptr, 32);
        ktr_val_t kparams = kv_tup(kn, 1);
        const ktr_val_t *plist = (const ktr_val_t *)kparams.ptr;
        nd->n_params = kparams.len;
        nd->params = nd->n_params ? (uint8_t *)malloc(nd->n_params) : NULL;
        for (uint32_t pi = 0; pi < nd->n_params; pi++) nd->params[pi] = (uint8_t)plist[pi].i;
        nd->compile_signature = kv_tup(kn, 2).i != 0;
        nd->effects = (uint8_t)kv_tup(kn, 3).i;
        ktr_val_t kgrp = kv_tup(kn, 4);
        const ktr_val_t *glist = (const ktr_val_t *)kgrp.ptr;
        nd->n_group = kgrp.len;
        nd->group = nd->n_group ? (uint8_t (*)[32])malloc((size_t)nd->n_group * 32u) : NULL;
        for (uint32_t gi = 0; gi < nd->n_group; gi++) memcpy(nd->group[gi], glist[gi].ptr, 32);
        nd->pc = (uint64_t)kv_tup(kn, 9).i;
        nd->test = kv_tup(kn, 10).i != 0;
    }

    /* Pass 2: regions (dec, pre, post, body) */
    for (size_t i = 0; i < out->n_nodes; i++) {
        ktr_val_t kn = nlist[i];
        for (int rk = 0; rk < 4; rk++) {
            marshal_region(&out->nodes[i].regions[rk], kv_tup(kn, 5u + (uint32_t)rk),
                           out->nodes, out->n_nodes, i);
        }
    }

    ktr_val_t kaliases = kv_tup(dm, 4);
    const ktr_val_t *alist = (const ktr_val_t *)kaliases.ptr;
    out->n_aliases = kaliases.len;
    out->aliases = out->n_aliases ? (CAlias *)calloc(out->n_aliases, sizeof(CAlias)) : NULL;
    for (size_t i = 0; i < out->n_aliases; i++) {
        ktr_val_t ka = alist[i];
        out->aliases[i].name = dup_kv_str(kv_tup(ka, 0), NULL);
        out->aliases[i].node_idx = find_node_idx(out->nodes, out->n_nodes,
                                                 (const uint8_t *)kv_tup(ka, 1).ptr);
    }

    out->listing = dup_kv_str(kv_tup(dm, 5), &out->listing_len);
    ktr_arena_reset();
    return true;
}

static void free_module(CModule *m) {
    for (size_t i = 0; i < m->n_strings; i++) {
        if (--m->strings[i]->rc == 0) free(m->strings[i]);
    }
    free(m->strings);
    for (size_t i = 0; i < m->n_blobs; i++) {
        if (--m->blobs[i]->rc == 0) free(m->blobs[i]);
    }
    free(m->blobs);
    for (size_t i = 0; i < m->n_nodes; i++) {
        CNode *nd = &m->nodes[i];
        free(nd->params);
        free(nd->group);
        for (int rk = 0; rk < 4; rk++) {
            CRegion *r = &nd->regions[rk];
            if (!r->present) continue;
            for (uint32_t bi = 0; bi < r->n_blocks; bi++) {
                CBlock *b = &r->blocks[bi];
                for (uint32_t oi = 0; oi < b->n_ops; oi++) free(b->ops[oi].args);
                free(b->ops);
                for (uint32_t ei = 0; ei < b->n_edges; ei++) free(b->edges[ei].args);
                free(b->edges);
                free(b->is_back_pred);
            }
            free(r->blocks);
        }
    }
    free(m->nodes);
    for (size_t i = 0; i < m->n_aliases; i++) free(m->aliases[i].name);
    free(m->aliases);
    free(m->listing);
    memset(m, 0, sizeof(*m));
}

/* =========================================================================
 * 7. Recording Virtual Machine (Exact Byte-for-Byte Trace Match)
 * ========================================================================= */

typedef struct Machine {
    const CModule *module;
    Journal       *log;
    uint64_t       ticks;
    uint64_t       contracts;
    uint64_t       max_steps;
    uint64_t       max_contracts;
    size_t         max_depth;
} Machine;

static bool check_utf8_valid(const uint8_t *p, size_t n) {
    size_t i = 0;
    while (i < n) {
        uint8_t c = p[i];
        if (c < 0x80u) {
            i += 1u;
        } else if ((c & 0xE0u) == 0xC0u && c >= 0xC2u && i + 1u < n && (p[i + 1u] & 0xC0u) == 0x80u) {
            i += 2u;
        } else if ((c & 0xF0u) == 0xE0u && i + 2u < n &&
                   (p[i + 1u] & 0xC0u) == 0x80u && (p[i + 2u] & 0xC0u) == 0x80u) {
            if ((c == 0xE0u && p[i + 1u] < 0xA0u) || (c == 0xEDu && p[i + 1u] >= 0xA0u)) return false;
            i += 3u;
        } else if ((c & 0xF8u) == 0xF0u && c <= 0xF4u && i + 3u < n &&
                   (p[i + 1u] & 0xC0u) == 0x80u && (p[i + 2u] & 0xC0u) == 0x80u &&
                   (p[i + 3u] & 0xC0u) == 0x80u) {
            if ((c == 0xF0u && p[i + 1u] < 0x90u) || (c == 0xF4u && p[i + 1u] >= 0x90u)) return false;
            i += 4u;
        } else {
            return false;
        }
    }
    return true;
}

static inline bool is_utf8_boundary(const uint8_t *p, size_t len, size_t idx) {
    if (idx > len) return false;
    if (idx == 0u || idx == len) return true;
    return (p[idx] & 0xC0u) != 0x80u;
}

static inline bool item_num(Item v, int64_t *out, Err *err) {
    if (v.kind != V_INT) return set_err(err, "expected i64");
    *out = v.i;
    return true;
}

static inline bool item_yes(Item v, bool *out, Err *err) {
    if (v.kind != V_BIT) return set_err(err, "expected bool");
    *out = (v.i != 0);
    return true;
}

static inline bool item_bytes(Item v, const RcBuf **out, Err *err) {
    if (v.kind != V_BYTES && v.kind != V_STR) return set_err(err, "expected bytes or text");
    *out = (const RcBuf *)v.ptr;
    return true;
}

static bool eval_op(
    const CModule *mod, uint8_t code, size_t x, const Item *a, uint32_t n_args,
    uint64_t row, Item *out, Err *err
) {
    switch (code) {
        case 1: {
            RcBuf *s = mod->strings[x];
            s->rc++;
            Item v = {row, 0, s, V_STR, 0};
            *out = v;
            return true;
        }
        case 2: {
            RcBuf *b = mod->blobs[x];
            b->rc++;
            Item v = {row, 0, b, V_BYTES, 0};
            *out = v;
            return true;
        }
        case 3: {
            Item v = item_clone(a[0]);
            v.origin = row;
            *out = v;
            return true;
        }
        case 16: case 17: case 18: case 19: case 20:
        case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30: {
            int64_t n = 0, m = 0;
            if ((code == 19 || code == 20)) {
                if (!item_num(a[1], &m, err)) return false;
                if (m == 0) return set_err(err, "E_DIV_ZERO");
                if (!item_num(a[0], &n, err)) return false;
            } else {
                if (!item_num(a[0], &n, err) || !item_num(a[1], &m, err)) return false;
            }
            /* Delegate checked/wrapping arithmetic to pure BAIFAI zero-alloc functions */
            int64_t ecode = ktr_vm_int_err(vi((int64_t)code), vi(n), vi(m)).i;
            if (ecode == 1) return set_err(err, "E_OVERFLOW");
            if (ecode == 2) return set_err(err, "E_DIV_ZERO");
            int64_t rval = ktr_vm_int_val(vi((int64_t)code), vi(n), vi(m)).i;
            *out = make_int(rval, row);
            return true;
        }
        case 21: {
            int64_t n = 0;
            if (!item_num(a[0], &n, err)) return false;
            if (ktr_vm_int_err(vi(21), vi(n), vi(0)).i != 0) return set_err(err, "E_OVERFLOW");
            *out = make_int(ktr_vm_int_val(vi(21), vi(n), vi(0)).i, row);
            return true;
        }
        case 32:
            *out = make_bit(item_cmp(a[0], a[1]) == 0, row);
            return true;
        case 33:
            *out = make_bit(item_cmp(a[0], a[1]) != 0, row);
            return true;
        case 34: case 35: case 36: case 37: {
            int64_t n = 0, m = 0;
            if (!item_num(a[0], &n, err) || !item_num(a[1], &m, err)) return false;
            bool b = (code == 34) ? (n < m) : (code == 35) ? (n <= m) : (code == 36) ? (n > m) : (n >= m);
            *out = make_bit(b, row);
            return true;
        }
        case 38: {
            bool b = false;
            if (!item_yes(a[0], &b, err)) return false;
            *out = make_bit(!b, row);
            return true;
        }
        case 39: case 40: {
            bool b0 = false, b1 = false;
            if (!item_yes(a[0], &b0, err) || !item_yes(a[1], &b1, err)) return false;
            *out = make_bit(code == 39 ? (b0 && b1) : (b0 || b1), row);
            return true;
        }
        case 41: {
            bool c = false;
            if (!item_yes(a[0], &c, err)) return false;
            Item v = item_clone(a[c ? 1 : 2]);
            v.origin = row;
            *out = v;
            return true;
        }
        case 48: {
            if (n_args == 0) {
                *out = make_unit(row);
                return true;
            }
            RcTuple *t = (RcTuple *)malloc(sizeof(RcTuple) + (size_t)n_args * sizeof(Item));
            if (!t) abort();
            t->rc = 1;
            t->len = n_args;
            for (uint32_t i = 0; i < n_args; i++) t->items[i] = item_clone(a[i]);
            Item v = {row, 0, t, V_TUPLE, 0};
            *out = v;
            return true;
        }
        case 49: {
            if (a[0].kind != V_TUPLE) return set_err(err, "expected tuple");
            const RcTuple *t = (const RcTuple *)a[0].ptr;
            if (x >= t->len) return set_err(err, "bad projection");
            Item v = item_clone(t->items[x]);
            v.origin = row;
            *out = v;
            return true;
        }
        case 50: {
            *out = make_sum((uint32_t)x, item_clone(a[0]), row);
            return true;
        }
        case 64: case 65: {
            const RcBuf *b = NULL;
            if (!item_bytes(a[0], &b, err)) return false;
            *out = make_int((int64_t)b->len, row);
            return true;
        }
        case 66: case 67: {
            const RcBuf *l = NULL, *r = NULL;
            if (!item_bytes(a[0], &l, err) || !item_bytes(a[1], &r, err)) return false;
            if (l->len + r->len > 268435456u) return set_err(err, "E_HEAP_LIMIT");
            size_t tot = l->len + r->len;
            RcBuf *nb = rcbuf_new(NULL, tot);
            if (l->len > 0) memcpy(nb->data, l->data, l->len);
            if (r->len > 0) memcpy(nb->data + l->len, r->data, r->len);
            if (code == 66 && !check_utf8_valid(nb->data, tot)) {
                free(nb);
                return set_err(err, "bad text");
            }
            Item v = {row, 0, nb, (code == 67) ? V_BYTES : V_STR, 0};
            *out = v;
            return true;
        }
        case 68: case 69: {
            const RcBuf *b = NULL;
            int64_t lo_i = 0, hi_i = 0;
            if (!item_bytes(a[0], &b, err) || !item_num(a[1], &lo_i, err) || !item_num(a[2], &hi_i, err)) {
                return false;
            }
            size_t lo = (size_t)lo_i;
            size_t hi = (size_t)hi_i;
            if (code == 68) {
                if (a[0].kind != V_STR) return set_err(err, "expected str");
                if (lo <= hi && hi <= b->len &&
                    is_utf8_boundary(b->data, b->len, lo) && is_utf8_boundary(b->data, b->len, hi)) {
                    RcBuf *sub = rcbuf_new(b->data + lo, hi - lo);
                    Item inner = {row, 0, sub, V_STR, 0};
                    *out = make_opt_some(inner, row);
                } else {
                    *out = make_opt_none(row);
                }
                return true;
            } else {
                if (lo <= hi && hi <= b->len) {
                    RcBuf *sub = rcbuf_new(b->data + lo, hi - lo);
                    Item inner = {row, 0, sub, V_BYTES, 0};
                    *out = make_opt_some(inner, row);
                } else {
                    *out = make_opt_none(row);
                }
                return true;
            }
        }
        case 70: {
            const RcBuf *b = NULL;
            int64_t idx_i = 0;
            if (!item_bytes(a[0], &b, err) || !item_num(a[1], &idx_i, err)) return false;
            size_t idx = (size_t)idx_i;
            if (idx < b->len) *out = make_opt_some(make_int((int64_t)b->data[idx], row), row);
            else              *out = make_opt_none(row);
            return true;
        }
        case 71: {
            const RcBuf *b = NULL;
            if (!item_bytes(a[0], &b, err)) return false;
            ((RcBuf *)b)->rc++;
            Item v = {row, 0, (void *)b, V_BYTES, 0};
            *out = v;
            return true;
        }
        case 72: {
            const RcBuf *b = NULL;
            if (!item_bytes(a[0], &b, err)) return false;
            if (check_utf8_valid(b->data, b->len)) {
                ((RcBuf *)b)->rc++;
                Item inner = {row, 0, (void *)b, V_STR, 0};
                *out = make_opt_some(inner, row);
            } else {
                *out = make_opt_none(row);
            }
            return true;
        }
        case 80: {
            Item v = {row, 0, NULL, V_LIST, 0};
            *out = v;
            return true;
        }
        case 81: {
            RcSeq *s = seq_from_slice(a, n_args);
            Item v = {row, 0, s, V_LIST, 0};
            *out = v;
            return true;
        }
        case 82: {
            if (a[0].kind != V_LIST) return set_err(err, "expected list");
            *out = make_int((int64_t)seq_len((const RcSeq *)a[0].ptr), row);
            return true;
        }
        case 83: {
            if (a[0].kind != V_LIST) return set_err(err, "expected list");
            RcSeq *ns = seq_push((const RcSeq *)a[0].ptr, a[1]);
            Item v = {row, 0, ns, V_LIST, 0};
            *out = v;
            return true;
        }
        case 84: {
            if (a[0].kind != V_LIST) return set_err(err, "expected list");
            int64_t idx_i = 0;
            if (!item_num(a[1], &idx_i, err)) return false;
            const Item *found = seq_get((const RcSeq *)a[0].ptr, (size_t)idx_i);
            if (found) *out = make_opt_some(item_clone(*found), row);
            else       *out = make_opt_none(row);
            return true;
        }
        case 85: {
            if (a[0].kind != V_LIST) return set_err(err, "expected list");
            int64_t idx_i = 0;
            if (!item_num(a[1], &idx_i, err)) return false;
            const RcSeq *s = (const RcSeq *)a[0].ptr;
            size_t idx = (size_t)idx_i;
            if (idx < seq_len(s)) {
                RcSeq *ns = seq_put(s, idx, a[2]);
                Item inner = {row, 0, ns, V_LIST, 0};
                *out = make_opt_some(inner, row);
            } else {
                *out = make_opt_none(row);
            }
            return true;
        }
        case 86: {
            Item v = {row, 0, NULL, V_MAP, 0};
            *out = v;
            return true;
        }
        case 87: {
            if (a[0].kind != V_MAP) return set_err(err, "expected map");
            *out = make_int((int64_t)map_sz((const MapNode *)a[0].ptr), row);
            return true;
        }
        case 88: {
            if (a[0].kind != V_MAP) return set_err(err, "expected map");
            const Item *found = map_find((const MapNode *)a[0].ptr, a[1]);
            if (found) *out = make_opt_some(item_clone(*found), row);
            else       *out = make_opt_none(row);
            return true;
        }
        case 89: {
            if (a[0].kind != V_MAP) return set_err(err, "expected map");
            MapNode *nm = map_insert((MapNode *)a[0].ptr, a[1], a[2]);
            Item v = {row, 0, nm, V_MAP, 0};
            *out = v;
            return true;
        }
        case 90: {
            if (a[0].kind != V_MAP) return set_err(err, "expected map");
            MapNode *nm = map_remove((MapNode *)a[0].ptr, a[1]);
            Item v = {row, 0, nm, V_MAP, 0};
            *out = v;
            return true;
        }
        case 91: {
            if (a[0].kind != V_MAP) return set_err(err, "expected map");
            RcSeq *ks = map_keys_seq((const MapNode *)a[0].ptr);
            Item v = {row, 0, ks, V_LIST, 0};
            *out = v;
            return true;
        }
        case 112: case 113: case 114: case 115: case 116:
            return set_err(err, "E_CAPABILITY");
        case 120: {
            bool ok = false;
            if (!item_yes(a[0], &ok, err)) return false;
            if (!ok) return set_err(err, "E_TEST_ASSERT");
            *out = make_unit(row);
            return true;
        }
        case 127:
            return set_err(err, "E_HOLE_REACHED");
        default:
            return set_err(err, "unsupported operation");
    }
}

static inline bool vm_tick(Machine *m, bool in_contract, uint64_t pc, char *out_kind, Err *err) {
    uint64_t *cnt = in_contract ? &m->contracts : &m->ticks;
    uint64_t  lim = in_contract ? m->max_contracts : m->max_steps;
    char      kch = in_contract ? 'C' : 'F';
    *cnt += 1ULL;
    if (__builtin_expect(*cnt > lim, 0)) {
        uint8_t *p = journal_begin_line(m->log, 128);
        *p++ = (uint8_t)kch;
        *p++ = ' ';
        p = put_u64_raw(p, pc);
        memcpy(p, " LIMIT ", 7);
        p = put_u64_raw(p + 7, *cnt);
        memcpy(p, " > ", 3);
        p = put_u64_raw(p + 3, lim);
        if (!journal_commit_line(m->log, p, err)) return false;
        return set_err(err, "E_RESOURCE");
    }
    *out_kind = kch;
    return true;
}

static inline bool vm_check_dec(int64_t n, int64_t prev, Err *err) {
    int64_t code = ktr_vm_check_decrease(vi(n), vi(prev)).i;
    if (code == 1) return set_err(err, "E_DEC_NEGATIVE");
    if (code == 2) return set_err(err, "E_DEC_NOT_DECREASING");
    return true;
}

typedef struct Frame {
    const Item *params;
    uint32_t    n_params;
    const Item *ret;
    Item       *regs;
    uint8_t    *reg_set;
    uint32_t    n_regs;
    Item       *slots;
    uint32_t    n_slots;
    uint32_t    cap_slots;
} Frame;

static inline bool frame_read_borrowed(const Frame *f, CArg a, Item *out, Err *err) {
    switch (a.tag) {
        case 0: *out = make_unit(0); return true;
        case 1: *out = make_bit(false, 0); return true;
        case 2: *out = make_bit(true, 0); return true;
        case 3: *out = make_int(a.val, 0); return true;
        case 4:
            if ((uint64_t)a.val < f->n_params) { *out = f->params[a.val]; return true; }
            break;
        case 5:
            if (f->ret) { *out = *f->ret; return true; }
            break;
        case 6:
            if ((uint64_t)a.val < f->n_slots) { *out = f->slots[a.val]; return true; }
            break;
        case 7:
            if ((uint64_t)a.val < f->n_regs && f->reg_set[a.val]) {
                *out = f->regs[a.val];
                return true;
            }
            break;
    }
    return set_err(err, "unbound operand");
}

static bool vm_invoke(
    Machine *m, int32_t node_idx, const Item *args, uint32_t n_args,
    bool has_prev, int64_t prev, size_t level, bool in_contract,
    Item *out, Err *err
);

static bool vm_run_region(
    Machine *m, int32_t own_idx, const CNode *own, const Item *call_args, uint32_t n_call_args,
    size_t level, bool call_in_contract, const CRegion *r, int kind,
    bool has_measure, int64_t measure, const Item *ret_val,
    Item *out, Err *err
) {
    bool c = call_in_contract || (kind != 3);
    Frame frame;
    frame.params = call_args;
    frame.n_params = n_call_args;
    frame.ret = ret_val;
    frame.n_regs = r->n_regs;
    frame.n_slots = 0;
    frame.cap_slots = 16;

    Item    stack_regs[64];
    uint8_t stack_rset[64];
    Item    stack_slots[16];
    if (r->n_regs <= 64) {
        frame.regs = stack_regs;
        frame.reg_set = stack_rset;
        if (r->n_regs > 0) memset(stack_rset, 0, r->n_regs);
    } else {
        frame.regs = (Item *)malloc((size_t)r->n_regs * sizeof(Item));
        frame.reg_set = (uint8_t *)calloc(r->n_regs, 1);
    }
    frame.slots = stack_slots;

    int64_t stack_last[32];
    uint8_t stack_has_last[32];
    int64_t *last_val = (r->n_blocks <= 32) ? stack_last : (int64_t *)malloc((size_t)r->n_blocks * sizeof(int64_t));
    uint8_t *has_last = (r->n_blocks <= 32) ? stack_has_last : (uint8_t *)calloc(r->n_blocks, 1);
    if (r->n_blocks <= 32 && r->n_blocks > 0) memset(stack_has_last, 0, r->n_blocks);

    Item    op_args_stack[16];
    Item   *op_args_heap = NULL;
    uint32_t op_args_cap = 16;

    Item    edge_stack[16];
    Item   *edge_heap = NULL;
    uint32_t edge_cap = 16;

    bool ok_ret = false;
    {
        uint8_t *p = journal_begin_line(m->log, 32);
        p = put_cstr(p, "REGION ");
        p = put_cstr(p, REGION_NAMES[kind]);
        if (!journal_commit_line(m->log, p, err)) goto cleanup;
    }

    int32_t prev_block = -1;
    uint32_t block = 0;

    for (;;) {
        const CBlock *b = &r->blocks[block];
        if (frame.n_slots != b->arity) {
            set_err(err, "block arity");
            goto cleanup;
        }

        for (uint32_t oi = 0; oi < b->n_ops; oi++) {
            const CIns *ins = &b->ops[oi];
            char tkind = 'F';
            if (!vm_tick(m, c, ins->pc, &tkind, err)) goto cleanup;

            Item *a = op_args_stack;
            if (__builtin_expect(ins->n_args > op_args_cap, 0)) {
                op_args_cap = ins->n_args * 2u;
                op_args_heap = (Item *)realloc(op_args_heap, (size_t)op_args_cap * sizeof(Item));
                a = op_args_heap;
            } else if (op_args_heap && ins->n_args > 16) {
                a = op_args_heap;
            }

            /* Clone operand items just like Rust frame.args() before executing/overwriting dst */
            uint32_t cloned_cnt = 0;
            for (uint32_t ai = 0; ai < ins->n_args; ai++) {
                Item tmp;
                if (!frame_read_borrowed(&frame, ins->args[ai], &tmp, err)) {
                    for (uint32_t k = 0; k < cloned_cnt; k++) item_drop(a[k]);
                    goto cleanup;
                }
                a[ai] = item_clone(tmp);
                cloned_cnt++;
            }

            if (ins->code == 96) {
                if (__builtin_expect(ins->bad_scc, 0)) {
                    for (uint32_t k = 0; k < cloned_cnt; k++) item_drop(a[k]);
                    set_err(err, "bad SCC call");
                    goto cleanup;
                }
                {
                    uint8_t *p = journal_begin_line(m->log, 64u + (size_t)ins->n_args * 48u);
                    *p++ = (uint8_t)tkind;
                    *p++ = ' ';
                    p = put_u64_raw(p, ins->pc);
                    memcpy(p, " call", 5);
                    p += 5;
                    for (uint32_t ai = 0; ai < ins->n_args; ai++) {
                        *p++ = ' ';
                        p = put_item_raw(p, a[ai]);
                    }
                    if (!journal_commit_line(m->log, p, err)) {
                        for (uint32_t k = 0; k < cloned_cnt; k++) item_drop(a[k]);
                        goto cleanup;
                    }
                }
                Item cal_res;
                bool pass_m = ins->same_scc && has_measure;
                bool cal_ok = vm_invoke(
                    m, ins->resolved_target, a, ins->n_args,
                    pass_m, pass_m ? measure : 0, level + 1u, c, &cal_res, err);
                for (uint32_t k = 0; k < cloned_cnt; k++) item_drop(a[k]);
                if (!cal_ok) goto cleanup;

                {
                    uint8_t *p = journal_begin_line(m->log, 96);
                    memcpy(p, "BIND ", 5);
                    p = put_u64_raw(p + 5, ins->pc);
                    *p++ = ' ';
                    *p++ = '%';
                    p = put_u64_raw(p, ins->dst);
                    *p++ = '=';
                    p = put_item_raw(p, cal_res);
                    if (!journal_commit_line(m->log, p, err)) {
                        item_drop(cal_res);
                        goto cleanup;
                    }
                }
                if (frame.reg_set[ins->dst]) item_drop(frame.regs[ins->dst]);
                frame.regs[ins->dst] = cal_res;
                frame.reg_set[ins->dst] = 1;
            } else {
                uint64_t row = m->log->rows + 1ULL;
                Item val;
                bool eok = eval_op(m->module, ins->code, ins->x, a, ins->n_args, row, &val, err);
                if (!eok) {
                    uint8_t *p = journal_begin_line(m->log, 128u + (size_t)ins->n_args * 48u + strlen(err->msg));
                    *p++ = (uint8_t)tkind;
                    *p++ = ' ';
                    p = put_u64_raw(p, ins->pc);
                    *p++ = ' ';
                    p = put_cstr(p, ins->op_str);
                    for (uint32_t ai = 0; ai < ins->n_args; ai++) {
                        *p++ = ' ';
                        p = put_item_raw(p, a[ai]);
                    }
                    memcpy(p, " ! ", 3);
                    p = put_cstr(p + 3, err->msg);
                    for (uint32_t k = 0; k < cloned_cnt; k++) item_drop(a[k]);
                    journal_commit_line(m->log, p, NULL);
                    goto cleanup;
                }
                {
                    uint8_t *p = journal_begin_line(m->log, 96u + (size_t)ins->n_args * 48u);
                    *p++ = (uint8_t)tkind;
                    *p++ = ' ';
                    p = put_u64_raw(p, ins->pc);
                    *p++ = ' ';
                    p = put_cstr(p, ins->op_str);
                    for (uint32_t ai = 0; ai < ins->n_args; ai++) {
                        *p++ = ' ';
                        p = put_item_raw(p, a[ai]);
                    }
                    memcpy(p, " -> %", 5);
                    p = put_u64_raw(p + 5, ins->dst);
                    *p++ = '=';
                    p = put_item_raw(p, val);
                    for (uint32_t k = 0; k < cloned_cnt; k++) item_drop(a[k]);
                    if (!journal_commit_line(m->log, p, err)) {
                        item_drop(val);
                        goto cleanup;
                    }
                }
                if (frame.reg_set[ins->dst]) item_drop(frame.regs[ins->dst]);
                frame.regs[ins->dst] = val;
                frame.reg_set[ins->dst] = 1;
            }
        }

        if (b->has_inv) {
            Item ok_it;
            if (!frame_read_borrowed(&frame, b->inv, &ok_it, err)) goto cleanup;
            {
                uint8_t *p = journal_begin_line(m->log, 96);
                memcpy(p, "INV ", 4);
                p = put_u64_raw(p + 4, b->pc);
                *p++ = ' ';
                p = put_item_raw(p, ok_it);
                if (!journal_commit_line(m->log, p, err)) goto cleanup;
            }
            bool inv_ok = false;
            if (!item_yes(ok_it, &inv_ok, err)) goto cleanup;
            if (!inv_ok) {
                set_err(err, "E_LOOP_INVARIANT");
                goto cleanup;
            }
        }

        if (b->header && b->has_dec) {
            Item dec_it;
            if (!frame_read_borrowed(&frame, b->dec, &dec_it, err)) goto cleanup;
            int64_t n = 0;
            if (!item_num(dec_it, &n, err)) goto cleanup;
            bool back = (prev_block >= 0) && (b->is_back_pred[(uint32_t)prev_block] != 0);
            {
                uint8_t *p = journal_begin_line(m->log, 128);
                memcpy(p, "RANK ", 5);
                p = put_u64_raw(p + 5, b->pc);
                *p++ = ' ';
                p = put_i64_raw(p, n);
                if (back) { memcpy(p, " back=true previous=", 20); p += 20; }
                else      { memcpy(p, " back=false previous=", 21); p += 21; }
                if (has_last[block]) {
                    memcpy(p, "Some(", 5);
                    p = put_i64_raw(p + 5, last_val[block]);
                    *p++ = ')';
                } else {
                    memcpy(p, "None", 4);
                    p += 4;
                }
                if (!journal_commit_line(m->log, p, err)) goto cleanup;
            }
            if (back && has_last[block]) {
                if (!vm_check_dec(n, last_val[block], err)) goto cleanup;
            }
            last_val[block] = n;
            has_last[block] = 1;
        }

        char tkind = 'F';
        if (!vm_tick(m, c, b->end, &tkind, err)) goto cleanup;

        Item tv;
        if (!frame_read_borrowed(&frame, b->arg, &tv, err)) goto cleanup;

        if (b->term == 0) {
            Item ret_owned = item_clone(tv);
            uint8_t *p = journal_begin_line(m->log, 96);
            *p++ = (uint8_t)tkind;
            *p++ = ' ';
            p = put_u64_raw(p, b->end);
            memcpy(p, " ret ", 5);
            p = put_item_raw(p + 5, ret_owned);
            if (!journal_commit_line(m->log, p, err)) {
                item_drop(ret_owned);
                goto cleanup;
            }
            *out = ret_owned;
            ok_ret = true;
            goto cleanup;
        }

        if (b->term >= 4) {
            uint8_t *p = journal_begin_line(m->log, 96);
            *p++ = (uint8_t)tkind;
            *p++ = ' ';
            p = put_u64_raw(p, b->end);
            memcpy(p, " trap S", 7);
            p = put_item_raw(p + 7, tv);
            if (!journal_commit_line(m->log, p, err)) goto cleanup;
            set_err(err, "E_TRAP");
            goto cleanup;
        }

        uint32_t edge_idx = 0;
        bool has_match_pay = false;
        Item match_pay = {0};

        if (b->term == 1) {
            edge_idx = 0;
        } else if (b->term == 2) {
            bool cond = false;
            if (!item_yes(tv, &cond, err)) goto cleanup;
            edge_idx = cond ? 0u : 1u;
        } else { /* term == 3: match */
            if (tv.kind != V_SUM) {
                set_err(err, "expected sum");
                goto cleanup;
            }
            edge_idx = tv.sum_tag;
            match_pay = ((const RcSum *)tv.ptr)->payload;
            has_match_pay = true;
        }

        if (edge_idx >= b->n_edges) {
            set_err(err, "bad branch");
            goto cleanup;
        }
        const CEdge *e = &b->edges[edge_idx];
        uint32_t tot_slots = e->n_args + (has_match_pay ? 1u : 0u);

        Item *next_args = edge_stack;
        if (__builtin_expect(tot_slots > edge_cap, 0)) {
            edge_cap = tot_slots * 2u;
            edge_heap = (Item *)realloc(edge_heap, (size_t)edge_cap * sizeof(Item));
            next_args = edge_heap;
        } else if (edge_heap && tot_slots > 16) {
            next_args = edge_heap;
        }

        uint32_t built = 0;
        if (has_match_pay) {
            next_args[built++] = item_clone(match_pay);
        }
        for (uint32_t ai = 0; ai < e->n_args; ai++) {
            Item ea;
            if (!frame_read_borrowed(&frame, e->args[ai], &ea, err)) {
                for (uint32_t k = 0; k < built; k++) item_drop(next_args[k]);
                goto cleanup;
            }
            next_args[built++] = item_clone(ea);
        }

        {
            uint8_t *p = journal_begin_line(m->log, 128u + (size_t)built * 48u);
            *p++ = (uint8_t)tkind;
            *p++ = ' ';
            p = put_u64_raw(p, b->end);
            *p++ = ' ';
            p = put_cstr(p, TERM_NAMES[b->term]);
            *p++ = ' ';
            p = put_item_raw(p, tv);
            memcpy(p, " -> B", 5);
            p = put_u64_raw(p + 5, e->to);
            for (uint32_t k = 0; k < built; k++) {
                *p++ = ' ';
                p = put_item_raw(p, next_args[k]);
            }
            if (!journal_commit_line(m->log, p, err)) {
                for (uint32_t k = 0; k < built; k++) item_drop(next_args[k]);
                goto cleanup;
            }
        }

        /* Replace frame.slots cleanly, releasing old slot references */
        for (uint32_t k = 0; k < frame.n_slots; k++) item_drop(frame.slots[k]);
        if (__builtin_expect(built > frame.cap_slots, 0)) {
            if (frame.slots != stack_slots) free(frame.slots);
            frame.cap_slots = built * 2u;
            frame.slots = (Item *)malloc((size_t)frame.cap_slots * sizeof(Item));
        }
        if (built > 0) memcpy(frame.slots, next_args, (size_t)built * sizeof(Item));
        frame.n_slots = built;
        prev_block = (int32_t)block;
        block = e->to;
    }

    (void)own_idx;
    (void)own;

cleanup:
    for (uint32_t i = 0; i < frame.n_regs; i++) {
        if (frame.reg_set[i]) item_drop(frame.regs[i]);
    }
    for (uint32_t i = 0; i < frame.n_slots; i++) item_drop(frame.slots[i]);
    if (frame.regs != stack_regs) {
        free(frame.regs);
        free(frame.reg_set);
    }
    if (frame.slots != stack_slots) free(frame.slots);
    if (last_val != stack_last) {
        free(last_val);
        free(has_last);
    }
    free(op_args_heap);
    free(edge_heap);
    return ok_ret;
}

static bool vm_invoke(
    Machine *m, int32_t node_idx, const Item *args, uint32_t n_args,
    bool has_prev, int64_t prev, size_t level, bool in_contract,
    Item *out, Err *err
) {
    if (node_idx < 0 || (size_t)node_idx >= m->module->n_nodes) {
        return set_err(err, "missing function");
    }
    const CNode *node = &m->module->nodes[node_idx];

    {
        uint8_t *p = journal_begin_line(m->log, 96u + (size_t)n_args * 48u);
        memcpy(p, "ENTER ", 6);
        p = put_u64_raw(p + 6, node->pc);
        memcpy(p, " D", 2);
        p = put_u64_raw(p + 2, (uint64_t)level);
        for (uint32_t i = 0; i < n_args; i++) {
            *p++ = ' ';
            p = put_item_raw(p, args[i]);
        }
        if (!journal_commit_line(m->log, p, err)) return false;
    }

    if (level >= m->max_depth) return set_err(err, "E_RESOURCE");
    if (node->test || node->effects != 0) return set_err(err, "E_UNSUPPORTED_ENTRY");
    if (node->n_params != n_args) return set_err(err, "E_ARGUMENT_COUNT");

    if (node->regions[1].present) {
        Item pre_v;
        if (!vm_run_region(m, node_idx, node, args, n_args, level, in_contract,
                           &node->regions[1], 1, false, 0, NULL, &pre_v, err)) {
            return false;
        }
        uint8_t *p = journal_begin_line(m->log, 64);
        memcpy(p, "PRE ", 4);
        p = put_item_raw(p + 4, pre_v);
        bool pre_ok = false;
        bool is_b = item_yes(pre_v, &pre_ok, err);
        item_drop(pre_v);
        if (!journal_commit_line(m->log, p, err)) return false;
        if (!is_b) return false;
        if (!pre_ok) return set_err(err, "E_PRECONDITION");
    }

    bool has_measure = false;
    int64_t measure = 0;
    if (node->regions[0].present) {
        Item dec_v;
        if (!vm_run_region(m, node_idx, node, args, n_args, level, in_contract,
                           &node->regions[0], 0, false, 0, NULL, &dec_v, err)) {
            return false;
        }
        int64_t n = 0;
        bool is_n = item_num(dec_v, &n, err);
        item_drop(dec_v);
        if (!is_n) return false;

        uint8_t *p = journal_begin_line(m->log, 96);
        memcpy(p, "DEC ", 4);
        p = put_i64_raw(p + 4, n);
        memcpy(p, " previous=", 10);
        p += 10;
        if (has_prev) {
            memcpy(p, "Some(", 5);
            p = put_i64_raw(p + 5, prev);
            *p++ = ')';
        } else {
            memcpy(p, "None", 4);
            p += 4;
        }
        if (!journal_commit_line(m->log, p, err)) return false;
        if (has_prev && !vm_check_dec(n, prev, err)) return false;
        has_measure = true;
        measure = n;
    }

    if (!node->regions[3].present) return set_err(err, "missing body");
    Item body_v;
    if (!vm_run_region(m, node_idx, node, args, n_args, level, in_contract,
                       &node->regions[3], 3, has_measure, measure, NULL, &body_v, err)) {
        return false;
    }

    if (node->regions[2].present) {
        Item post_v;
        if (!vm_run_region(m, node_idx, node, args, n_args, level, in_contract,
                           &node->regions[2], 2, false, 0, &body_v, &post_v, err)) {
            item_drop(body_v);
            return false;
        }
        uint8_t *p = journal_begin_line(m->log, 64);
        memcpy(p, "POST ", 5);
        p = put_item_raw(p + 5, post_v);
        bool post_ok = false;
        bool is_b = item_yes(post_v, &post_ok, err);
        item_drop(post_v);
        if (!journal_commit_line(m->log, p, err)) {
            item_drop(body_v);
            return false;
        }
        if (!is_b) {
            item_drop(body_v);
            return false;
        }
        if (!post_ok) {
            item_drop(body_v);
            return set_err(err, "E_POSTCONDITION");
        }
    }

    {
        uint8_t *p = journal_begin_line(m->log, 96);
        memcpy(p, "LEAVE ", 6);
        p = put_u64_raw(p + 6, node->pc);
        memcpy(p, " D", 2);
        p = put_u64_raw(p + 2, (uint64_t)level);
        *p++ = ' ';
        p = put_item_raw(p, body_v);
        if (!journal_commit_line(m->log, p, err)) {
            item_drop(body_v);
            return false;
        }
    }

    *out = body_v;
    return true;
}

/* =========================================================================
 * 8. CLI Commands: record, check, resume, inspect, and driver.py Bridge
 * ========================================================================= */

static const char *COMPILE_ENTRY = "selfhost.compile_wire_to_bf";

typedef struct RunCfg {
    uint32_t version;
    char    *entry;
    char    *input;
    char    *compiler;
    uint64_t max_steps;
    size_t   max_depth;
    bool     compress;
} RunCfg;

static void free_runcfg(RunCfg *c) {
    free(c->entry);
    free(c->input);
    free(c->compiler);
    memset(c, 0, sizeof(*c));
}

static bool parse_run_json_via_baifai(const uint8_t *raw, size_t len, RunCfg *out, Err *err) {
    memset(out, 0, sizeof(*out));
    if (len > 1048576u) return set_err(err, "bad run specification");
    ktr_arena_reset();
    ktr_val_t r = ktr_parse_and_validate_run_json(vb_bytes(raw, len));
    if (r.tag == 0u) {
        char *em = dup_kv_str(kv_pay(r), NULL);
        ktr_arena_reset();
        set_err(err, em);
        free(em);
        return false;
    }
    ktr_val_t t = kv_pay(r);
    out->version   = (uint32_t)kv_tup(t, 0).i;
    out->entry     = dup_kv_str(kv_tup(t, 1), NULL);
    out->input     = dup_kv_str(kv_tup(t, 2), NULL);
    out->compiler  = dup_kv_str(kv_tup(t, 3), NULL);
    out->max_steps = (uint64_t)kv_tup(t, 4).i;
    out->max_depth = (size_t)(uint64_t)kv_tup(t, 5).i;
    out->compress  = kv_tup(t, 6).i != 0;
    ktr_arena_reset();
    return true;
}

static void format_item_str(Item v, char out_buf[64]) {
    uint8_t *end = put_item_raw((uint8_t *)out_buf, v);
    *end = '\0';
}

static bool execute_dir(const char *dir, JournalMode mode, bool *out_ok, Err *err) {
    bool check  = (mode == MODE_CHECK);
    bool resume = (mode == MODE_RESUME);

    char p_run[PATH_MAX], p_comp[PATH_MAX], p_in[PATH_MAX];
    join_path(p_run, sizeof(p_run), dir, "run.json");
    join_path(p_comp, sizeof(p_comp), dir, "compiler.bf");
    join_path(p_in, sizeof(p_in), dir, "input");

    uint8_t *raw = NULL, *bin = NULL, *input = NULL;
    size_t raw_len = 0, bin_len = 0, in_len = 0;
    RunCfg cfg;
    memset(&cfg, 0, sizeof(cfg));

    if (!read_whole_file(p_run, &raw, &raw_len, err)) return false;
    if (!parse_run_json_via_baifai(raw, raw_len, &cfg, err)) {
        free(raw);
        return false;
    }
    if (!read_whole_file(p_comp, &bin, &bin_len, err)) {
        free(raw);
        free_runcfg(&cfg);
        return false;
    }
    if (!read_whole_file(p_in, &input, &in_len, err)) {
        free(raw);
        free(bin);
        free_runcfg(&cfg);
        return false;
    }

    char bin_sha[65], in_sha[65];
    prover_sha256(bin, bin_len, NULL, bin_sha);
    prover_sha256(input, in_len, NULL, in_sha);
    if (strcmp(cfg.compiler, bin_sha) != 0 || strcmp(cfg.input, in_sha) != 0) {
        free(raw); free(bin); free(input); free_runcfg(&cfg);
        return set_err(err, "changed input bytes");
    }

    if (resume) {
        char p_res[PATH_MAX];
        join_path(p_res, sizeof(p_res), dir, "result.json");
        if (path_exists(p_res)) {
            free(raw); free(bin); free(input); free_runcfg(&cfg);
            return set_err(err, "already sealed, use check");
        }
        if (!journal_require_prefix(dir, cfg.compress, err)) {
            free(raw); free(bin); free(input); free_runcfg(&cfg);
            return false;
        }
        const char *tails[5] = {
            "trace/partial",
            ".output.bf.writing",
            ".result.json.writing",
            ".listing.txt.writing",
            ".output.bin.writing",
        };
        const char *flat_tails[5] = {
            "trace-partial",
            ".output.bf.writing",
            ".result.json.writing",
            ".listing.txt.writing",
            ".output.bin.writing",
        };
        for (int ti = 0; ti < 5; ti++) {
            char src_p[PATH_MAX];
            join_path(src_p, sizeof(src_p), dir, tails[ti]);
            if (path_is_regular(src_p)) {
                char dst_p[PATH_MAX];
                snprintf(dst_p, sizeof(dst_p), "%s/unsealed-%s-%d", dir, flat_tails[ti], (int)getpid());
                if (rename(src_p, dst_p) != 0) {
                    free(raw); free(bin); free(input); free_runcfg(&cfg);
                    return set_err_errno(err, dst_p);
                }
            }
        }
    }

    Journal log;
    if (!journal_open(&log, dir, mode, cfg.compress, err)) {
        free(raw); free(bin); free(input); free_runcfg(&cfg);
        return false;
    }

    uint64_t ticks = 0;
    uint64_t contracts = 0;
    char    *value_str = NULL;
    uint8_t *out_data = NULL;
    size_t   out_data_len = 0;
    bool     has_out_data = false;
    bool     inner_ok = false;
    Err      inner_err = {{0}};

    CModule mod;
    memset(&mod, 0, sizeof(mod));
    bool is_compile = (strcmp(cfg.entry, COMPILE_ENTRY) == 0);

    do {
        if (!decode_module_via_baifai(bin, bin_len, &mod, &inner_err)) break;
        if (!checked_file(dir, "listing.txt", (const uint8_t *)mod.listing, mod.listing_len, check, &inner_err)) break;

        int32_t entry_idx = -1;
        for (size_t i = 0; i < mod.n_aliases; i++) {
            if (strcmp(mod.aliases[i].name, cfg.entry) == 0) {
                entry_idx = mod.aliases[i].node_idx;
                break;
            }
        }
        if (entry_idx < 0) {
            set_err(&inner_err, "missing entry");
            break;
        }
        const CNode *entry = &mod.nodes[entry_idx];
        bool all_i64 = true;
        for (uint32_t pi = 0; pi < entry->n_params; pi++) {
            if (entry->params[pi] != 2u) { all_i64 = false; break; }
        }
        bool any_effectful = false;
        for (size_t ni = 0; ni < mod.n_nodes; ni++) {
            if (mod.nodes[ni].effects != 0u) { any_effectful = true; break; }
        }

        ktr_arena_reset();
        ktr_val_t gate = ktr_check_entry_gate(
            vi((int64_t)mod.flags), vb_bool(any_effectful),
            vb_bool(is_compile), vb_bool(entry->compile_signature), vb_bool(all_i64));
        if (gate.len > 0) {
            char *gs = dup_kv_str(gate, NULL);
            ktr_arena_reset();
            set_err(&inner_err, gs);
            free(gs);
            break;
        }
        ktr_arena_reset();

        Item *call_args = NULL;
        uint32_t n_call_args = 0;
        if (is_compile) {
            n_call_args = 1;
            call_args = (Item *)malloc(sizeof(Item));
            RcBuf *ib = rcbuf_new(input, in_len);
            Item iv = {0, 0, ib, V_BYTES, 0};
            call_args[0] = iv;
        } else {
            if (in_len > 67108864u) {
                set_err(&inner_err, "input too large");
                break;
            }
            ktr_arena_reset();
            ktr_val_t pr = ktr_parse_int_args_json(vb_bytes(input, in_len));
            if (pr.tag == 0u) {
                char *em = dup_kv_str(kv_pay(pr), NULL);
                ktr_arena_reset();
                set_err(&inner_err, em);
                free(em);
                break;
            }
            ktr_val_t ilist = kv_pay(pr);
            const ktr_val_t *items = (const ktr_val_t *)ilist.ptr;
            n_call_args = ilist.len;
            call_args = n_call_args ? (Item *)malloc((size_t)n_call_args * sizeof(Item)) : NULL;
            for (uint32_t i = 0; i < n_call_args; i++) {
                call_args[i] = make_int(items[i].i, 0);
            }
            ktr_arena_reset();
        }

        Machine machine;
        machine.module = &mod;
        machine.log = &log;
        machine.ticks = 0;
        machine.contracts = 0;
        machine.max_steps = cfg.max_steps;
        machine.max_contracts = (uint64_t)ktr_vm_contract_limit(vi((int64_t)cfg.max_steps)).i;
        machine.max_depth = cfg.max_depth;

        Item ret_v = {0};
        bool inv_ok = vm_invoke(&machine, entry_idx, call_args, n_call_args,
                                false, 0, 0, false, &ret_v, &inner_err);
        ticks = machine.ticks;
        contracts = machine.contracts;
        for (uint32_t i = 0; i < n_call_args; i++) item_drop(call_args[i]);
        free(call_args);

        if (!inv_ok) break;

        char summary[64];
        format_item_str(ret_v, summary);

        if (is_compile) {
            if (ret_v.kind == V_SUM && ret_v.sum_tag == 1u) {
                Item pay = ((const RcSum *)ret_v.ptr)->payload;
                if (pay.kind != V_BYTES) {
                    item_drop(ret_v);
                    set_err(&inner_err, "compiler returned non-bytes");
                    break;
                }
                const RcBuf *ob = (const RcBuf *)pay.ptr;
                out_data_len = ob->len;
                out_data = (uint8_t *)malloc(out_data_len ? out_data_len : 1u);
                if (out_data_len > 0) memcpy(out_data, ob->data, out_data_len);
                has_out_data = true;
                value_str = strdup(summary);
                item_drop(ret_v);
                inner_ok = true;
            } else if (ret_v.kind == V_SUM && ret_v.sum_tag == 0u) {
                Item pay = ((const RcSum *)ret_v.ptr)->payload;
                if (pay.kind != V_STR) {
                    item_drop(ret_v);
                    set_err(&inner_err, "malformed diagnostic");
                    break;
                }
                const RcBuf *sb = (const RcBuf *)pay.ptr;
                ktr_arena_reset();
                ktr_val_t rj = ktr_format_reject(vb_str((const char *)sb->data, sb->len));
                value_str = dup_kv_str(rj, NULL);
                ktr_arena_reset();
                item_drop(ret_v);
                /* Recorded as REJECT "..." below */
                inner_ok = false;
            } else {
                item_drop(ret_v);
                set_err(&inner_err, "invalid compiler ABI");
                break;
            }
        } else {
            if (ret_v.kind == V_BYTES) {
                const RcBuf *ob = (const RcBuf *)ret_v.ptr;
                out_data_len = ob->len;
                out_data = (uint8_t *)malloc(out_data_len ? out_data_len : 1u);
                if (out_data_len > 0) memcpy(out_data, ob->data, out_data_len);
                has_out_data = true;
                value_str = strdup(summary);
                item_drop(ret_v);
                inner_ok = true;
            } else if (ret_v.kind == V_INT || ret_v.kind == V_UNIT || ret_v.kind == V_BIT) {
                value_str = strdup(summary);
                item_drop(ret_v);
                inner_ok = true;
            } else {
                item_drop(ret_v);
                set_err(&inner_err, "unsupported result type");
                break;
            }
        }
    } while (0);

    free_module(&mod);
    free(bin);
    free(input);

    const char *status = NULL;
    if (inner_ok) {
        status = "returned";
    } else if (value_str && strncmp(value_str, "REJECT ", 7) == 0) {
        status = "rejected";
    } else if (strncmp(inner_err.msg, "E_", 2) == 0) {
        status = "failed";
        value_str = strdup(inner_err.msg);
    } else {
        *err = inner_err;
        free(value_str);
        free(out_data);
        free(raw);
        free_runcfg(&cfg);
        journal_destroy(&log);
        return false;
    }

    {
        uint8_t *p = journal_begin_line(&log, 128u + strlen(value_str));
        memcpy(p, "HALT ", 5);
        p = put_cstr(p + 5, status);
        *p++ = ' ';
        p = put_cstr(p, value_str);
        memcpy(p, " F=", 3);
        p = put_u64_raw(p + 3, ticks);
        memcpy(p, " C=", 3);
        p = put_u64_raw(p + 3, contracts);
        if (!journal_commit_line(&log, p, err)) {
            free(value_str); free(out_data); free(raw); free_runcfg(&cfg); journal_destroy(&log);
            return false;
        }
    }
    if (!journal_finish(&log, err)) {
        free(value_str); free(out_data); free(raw); free_runcfg(&cfg); journal_destroy(&log);
        return false;
    }

    const char *out_name = is_compile ? "output.bf" : "output.bin";
    const char *both[2] = {"output.bf", "output.bin"};
    for (int fi = 0; fi < 2; fi++) {
        char fp[PATH_MAX];
        join_path(fp, sizeof(fp), dir, both[fi]);
        if ((!has_out_data || strcmp(out_name, both[fi]) != 0) && path_exists(fp)) {
            free(value_str); free(out_data); free(raw); free_runcfg(&cfg); journal_destroy(&log);
            return set_err(err, "unexpected output file");
        }
    }
    if (has_out_data) {
        if (!checked_file(dir, out_name, out_data, out_data_len, check, err)) {
            free(value_str); free(out_data); free(raw); free_runcfg(&cfg); journal_destroy(&log);
            return false;
        }
    }

    char cfg_sha[65], out_sha[65];
    prover_sha256(raw, raw_len, NULL, cfg_sha);
    if (has_out_data) prover_sha256(out_data, out_data_len, NULL, out_sha);
    else              out_sha[0] = '\0';

    ktr_arena_reset();
    ktr_val_t recs = ktr_format_receipts(
        vb_str(status, strlen(status)),
        vb_str(value_str, strlen(value_str)),
        vi((int64_t)ticks),
        vi((int64_t)contracts),
        vi((int64_t)log.rows),
        vi((int64_t)log.parts),
        vb_str(cfg_sha, 64),
        vb_bool(has_out_data),
        vi((int64_t)out_data_len),
        vb_str(out_sha, has_out_data ? 64 : 0));

    size_t pretty_len = 0;
    char *pretty  = dup_kv_str(kv_tup(recs, 0), &pretty_len);
    char *compact = dup_kv_str(kv_tup(recs, 1), NULL);
    ktr_arena_reset();

    bool wf_ok = checked_file(dir, "result.json", (const uint8_t *)pretty, pretty_len, check, err);
    if (wf_ok) {
        printf("%s\n", compact);
        fflush(stdout);
        *out_ok = check || (strcmp(status, "returned") == 0);
    }

    free(pretty);
    free(compact);
    free(value_str);
    free(out_data);
    free(raw);
    free_runcfg(&cfg);
    journal_destroy(&log);
    return wf_ok;
}

static bool parse_strict_i64(const char *s, int64_t *out, Err *err) {
    if (!s || !s[0]) return set_err(err, "invalid integer");
    size_t i = 0;
    bool neg = false;
    if (s[0] == '-') { neg = true; i = 1; }
    else if (s[0] == '+') { i = 1; }
    if (!s[i]) return set_err(err, "invalid integer");
    int64_t acc = 0; /* negative accumulator */
    int64_t lim_d = neg ? 8 : 7;
    for (; s[i]; i++) {
        if (s[i] < '0' || s[i] > '9') return set_err(err, "invalid integer");
        int64_t d = s[i] - '0';
        if (acc < -922337203685477580LL || (acc == -922337203685477580LL && d > lim_d)) {
            return set_err(err, "integer overflow");
        }
        acc = acc * 10LL - d;
    }
    *out = neg ? acc : -acc;
    return true;
}

static bool parse_strict_u64(const char *s, uint64_t *out, Err *err) {
    if (!s || !s[0]) return set_err(err, "invalid unsigned integer");
    size_t i = (s[0] == '+') ? 1u : 0u;
    if (!s[i]) return set_err(err, "invalid unsigned integer");
    uint64_t acc = 0;
    for (; s[i]; i++) {
        if (s[i] < '0' || s[i] > '9') return set_err(err, "invalid unsigned integer");
        uint64_t d = (uint64_t)(s[i] - '0');
        if (acc > 1844674407370955161ULL || (acc == 1844674407370955161ULL && d > 5ULL)) {
            return set_err(err, "unsigned integer overflow");
        }
        acc = acc * 10ULL + d;
    }
    *out = acc;
    return true;
}

static bool cmd_record(int argc, char **argv, bool *out_ok, Err *err) {
    if (argc < 1) return set_err(err, "missing compiler");
    const char *compiler = argv[0];
    const char *dir = "build-record";
    const char *entry = COMPILE_ENTRY;
    const char *source = NULL;
    uint64_t max_steps = 500000000ULL;
    uint64_t max_depth = 4096ULL;
    bool compress = false;

    int64_t *values = NULL;
    size_t n_vals = 0, cap_vals = 0;

    for (int i = 1; i < argc; i++) {
        const char *k = argv[i];
        if (strcmp(k, "--out") == 0) {
            if (++i >= argc) { free(values); return set_err(err, "missing directory"); }
            dir = argv[i];
        } else if (strcmp(k, "--entry") == 0) {
            if (++i >= argc) { free(values); return set_err(err, "missing entry"); }
            entry = argv[i];
        } else if (strcmp(k, "--arg") == 0) {
            if (++i >= argc) { free(values); return set_err(err, "missing integer"); }
            int64_t v = 0;
            if (!parse_strict_i64(argv[i], &v, err)) { free(values); return false; }
            if (n_vals == cap_vals) {
                cap_vals = cap_vals ? cap_vals * 2u : 8u;
                values = (int64_t *)realloc(values, cap_vals * sizeof(int64_t));
            }
            values[n_vals++] = v;
        } else if (strcmp(k, "--max-steps") == 0) {
            if (++i >= argc) { free(values); return set_err(err, "missing limit"); }
            if (!parse_strict_u64(argv[i], &max_steps, err)) { free(values); return false; }
        } else if (strcmp(k, "--max-depth") == 0) {
            if (++i >= argc) { free(values); return set_err(err, "missing depth"); }
            if (!parse_strict_u64(argv[i], &max_depth, err)) { free(values); return false; }
        } else if (strcmp(k, "--compress") == 0) {
            compress = true;
        } else if (k[0] != '-' && source == NULL) {
            source = k;
        } else {
            free(values);
            return set_err_fmt_s(err, "unknown argument ", k);
        }
    }

    if (max_depth == 0ULL || max_depth > 4096ULL) {
        free(values);
        return set_err(err, "depth must be 1..4096");
    }

    uint8_t *input = NULL;
    size_t in_len = 0;
    if (strcmp(entry, COMPILE_ENTRY) == 0) {
        if (n_vals > 0) { free(values); return set_err(err, "compiler takes a wire file"); }
        if (!source) { free(values); return set_err(err, "missing input file"); }
        if (!read_whole_file(source, &input, &in_len, err)) { free(values); return false; }
    } else {
        if (source) { free(values); return set_err(err, "use --arg for integer functions"); }
        ktr_arena_reset();
        ktr_val_t *kv_arr = n_vals ? (ktr_val_t *)malloc(n_vals * sizeof(ktr_val_t)) : NULL;
        for (size_t i = 0; i < n_vals; i++) kv_arr[i] = vi(values[i]);
        ktr_val_t kl = {KTR_V_LIST, 0, (uint32_t)n_vals, 0, kv_arr};
        ktr_val_t jb = ktr_format_int_args_json(kl);
        in_len = jb.len;
        input = (uint8_t *)malloc(in_len ? in_len : 1u);
        if (in_len > 0) memcpy(input, jb.ptr, in_len);
        free(kv_arr);
        ktr_arena_reset();
    }
    free(values);

    uint8_t *bin = NULL;
    size_t bin_len = 0;
    if (!read_whole_file(compiler, &bin, &bin_len, err)) {
        free(input);
        return false;
    }

    char comp_sha[65], in_sha[65];
    prover_sha256(bin, bin_len, NULL, comp_sha);
    prover_sha256(input, in_len, NULL, in_sha);

    ktr_arena_reset();
    ktr_val_t run_s = ktr_format_run_json(
        vi(1),
        vb_str(entry, strlen(entry)),
        vb_str(in_sha, 64),
        vb_str(comp_sha, 64),
        vi((int64_t)max_steps),
        vi((int64_t)max_depth),
        vb_bool(compress));
    size_t run_len = 0;
    char *run_json = dup_kv_str(run_s, &run_len);
    ktr_arena_reset();

    if (mkdir(dir, 0777) != 0) {
        free(bin); free(input); free(run_json);
        return set_err_errno(err, dir);
    }
    bool setup_ok =
        atomic_write(dir, "compiler.bf", bin, bin_len, err) &&
        atomic_write(dir, "input", input, in_len, err) &&
        atomic_write(dir, "run.json", (const uint8_t *)run_json, run_len, err);
    free(bin);
    free(input);
    free(run_json);
    if (!setup_ok) return false;

    return execute_dir(dir, MODE_NEW, out_ok, err);
}

static bool cmd_inspect(const char *path, bool *out_ok, Err *err) {
    uint8_t *bin = NULL;
    size_t len = 0;
    if (!read_whole_file(path, &bin, &len, err)) return false;
    CModule mod;
    if (!decode_module_via_baifai(bin, len, &mod, err)) {
        free(bin);
        return false;
    }
    char sha[65];
    prover_sha256(bin, len, NULL, sha);
    ktr_arena_reset();
    ktr_val_t out = ktr_format_inspect(
        vi((int64_t)len),
        vi((int64_t)mod.n_nodes),
        vi((int64_t)mod.n_aliases),
        vb_str(sha, 64),
        vb_str(mod.listing, mod.listing_len));
    fwrite(out.ptr, 1u, out.len, stdout);
    fputc('\n', stdout);
    fflush(stdout);
    ktr_arena_reset();
    free_module(&mod);
    free(bin);
    *out_ok = true;
    return true;
}

static void resolve_current_exe(const char *argv0, char out[PATH_MAX]) {
#ifdef __APPLE__
    char raw[PATH_MAX];
    uint32_t sz = (uint32_t)sizeof(raw);
    if (_NSGetExecutablePath(raw, &sz) == 0) {
        if (realpath(raw, out)) return;
        snprintf(out, PATH_MAX, "%s", raw);
        return;
    }
#endif
    if (realpath(argv0, out)) return;
    snprintf(out, PATH_MAX, "%s", argv0);
}

static void resolve_driver_py(const char *exe_path, char out[PATH_MAX]) {
    /* Prefer <exe_dir>/../../tools/driver.py so relocated checkouts work too */
    char tmp[PATH_MAX];
    snprintf(tmp, sizeof(tmp), "%s", exe_path);
    for (int i = 0; i < 3; i++) {
        char *slash = strrchr(tmp, '/');
        if (slash) *slash = '\0';
    }
    snprintf(out, PATH_MAX, "%s/tools/driver.py", tmp);
    if (path_is_regular(out)) return;
#ifdef BAIFAIPROVER_ROOT
    snprintf(out, PATH_MAX, "%s/tools/driver.py", BAIFAIPROVER_ROOT);
#endif
}

static bool delegate_driver(int argc, char **argv, bool *out_ok, Err *err) {
    char exe[PATH_MAX], driver[PATH_MAX];
    resolve_current_exe(argv[0], exe);
    resolve_driver_py(exe, driver);

    pid_t pid = fork();
    if (pid < 0) return set_err_errno(err, "fork");
    if (pid == 0) {
        setenv("BAIFAIPROVER", exe, 1);
        char **pargv = (char **)malloc(((size_t)argc + 2u) * sizeof(char *));
        pargv[0] = "python3";
        pargv[1] = driver;
        for (int i = 1; i < argc; i++) pargv[i + 1] = argv[i];
        pargv[argc + 1] = NULL;
        execvp("python3", pargv);
        _exit(127);
    }
    int status = 0;
    while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {}
    *out_ok = WIFEXITED(status) && (WEXITSTATUS(status) == 0);
    return true;
}

typedef struct MainCtx {
    int    argc;
    char **argv;
    bool   ok;
    bool   no_err;
    Err    err;
} MainCtx;

static void *worker_main(void *arg) {
    MainCtx *ctx = (MainCtx *)arg;
    int argc = ctx->argc;
    char **argv = ctx->argv;
    if (argc >= 2 && strcmp(argv[1], "record") == 0) {
        ctx->no_err = cmd_record(argc - 2, argv + 2, &ctx->ok, &ctx->err);
    } else if (argc == 3 && strcmp(argv[1], "check") == 0) {
        ctx->no_err = execute_dir(argv[2], MODE_CHECK, &ctx->ok, &ctx->err);
    } else if (argc == 3 && strcmp(argv[1], "resume") == 0) {
        ctx->no_err = execute_dir(argv[2], MODE_RESUME, &ctx->ok, &ctx->err);
    } else if (argc == 3 && strcmp(argv[1], "inspect") == 0) {
        ctx->no_err = cmd_inspect(argv[2], &ctx->ok, &ctx->err);
    } else {
        ctx->no_err = delegate_driver(argc, argv, &ctx->ok, &ctx->err);
    }
    return NULL;
}

int main(int argc, char **argv) {
    MainCtx ctx;
    memset(&ctx, 0, sizeof(ctx));
    ctx.argc = argc;
    ctx.argv = argv;

    /* Match original 128 MiB thread stack for deep (up to 4096) guest call chains */
    pthread_attr_t attr;
    pthread_t th;
    bool spawned = false;
    if (pthread_attr_init(&attr) == 0) {
        if (pthread_attr_setstacksize(&attr, 128ULL * 1024ULL * 1024ULL) == 0) {
            if (pthread_create(&th, &attr, worker_main, &ctx) == 0) {
                spawned = true;
            }
        }
        pthread_attr_destroy(&attr);
    }
    if (spawned) {
        pthread_join(th, NULL);
    } else {
        worker_main(&ctx);
    }

    if (!ctx.no_err) {
        fprintf(stderr, "baifaiprover: %s\n", ctx.err.msg);
        return 2;
    }
    return ctx.ok ? 0 : 1;
}
