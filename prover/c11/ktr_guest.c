/* Auto-generated Freestanding C11 BAIFAI Guest Runtime (Steam + PS5 Prospero) */
#include "ktr_abi.h"

#ifndef KTR_ARENA_BYTES
#define KTR_ARENA_BYTES (64u * 1024u * 1024u)
#endif

#if defined(__GNUC__) || defined(__clang__)
#define KTR_MAYBE_UNUSED __attribute__((unused))
#else
#define KTR_MAYBE_UNUSED
#endif

static uint8_t g_ktr_arena[KTR_ARENA_BYTES];
static size_t  g_ktr_offset = 0u;

void ktr_arena_reset(void) { g_ktr_offset = 0u; }
size_t ktr_arena_used(void) { return g_ktr_offset; }

__attribute__((noreturn)) static void ktr_fault(void) {
    __builtin_trap();
}

KTR_MAYBE_UNUSED static void *ktr_alloc(size_t n) {
    size_t aligned = (n + 7u) & ~((size_t)7u);
    if (aligned == 0u) aligned = 8u;
    if (aligned > KTR_ARENA_BYTES - g_ktr_offset) ktr_fault();
    void *p = &g_ktr_arena[g_ktr_offset];
    g_ktr_offset += aligned;
    return p;
}

KTR_MAYBE_UNUSED static void ktr_memcpy(void *dst, const void *src, size_t n) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    for (size_t i = 0; i < n; i++) d[i] = s[i];
}

KTR_MAYBE_UNUSED static inline ktr_val_t v_unit(void) { ktr_val_t v = {KTR_V_UNIT, 0, 0, 0, NULL}; return v; }
KTR_MAYBE_UNUSED static inline ktr_val_t v_bool(int b) { ktr_val_t v = {KTR_V_BOOL, 0, 0, b ? 1 : 0, NULL}; return v; }
KTR_MAYBE_UNUSED static inline ktr_val_t v_i64(int64_t x) { ktr_val_t v = {KTR_V_I64, 0, 0, x, NULL}; return v; }
KTR_MAYBE_UNUSED static inline ktr_val_t v_str(const char *s, uint32_t n) { ktr_val_t v = {KTR_V_STR, 0, n, 0, s}; return v; }
KTR_MAYBE_UNUSED static inline ktr_val_t v_bytes(const uint8_t *b, uint32_t n) { ktr_val_t v = {KTR_V_BYTES, 0, n, 0, b}; return v; }

KTR_MAYBE_UNUSED static ktr_val_t v_tup(const ktr_val_t *xs, uint32_t n) {
    ktr_val_t *buf = (ktr_val_t *)ktr_alloc((size_t)n * sizeof(ktr_val_t));
    if (n > 0u) ktr_memcpy(buf, xs, (size_t)n * sizeof(ktr_val_t));
    ktr_val_t v = {KTR_V_TUP, 0, n, 0, buf};
    return v;
}

KTR_MAYBE_UNUSED static inline ktr_val_t v_proj(ktr_val_t t, uint32_t idx) {
    if (idx >= t.len) ktr_fault();
    return ((const ktr_val_t *)t.ptr)[idx];
}

KTR_MAYBE_UNUSED static ktr_val_t v_inj(uint32_t tag, ktr_val_t pay) {
    ktr_val_t *slot = (ktr_val_t *)ktr_alloc(sizeof(ktr_val_t));
    *slot = pay;
    ktr_val_t v = {KTR_V_SUM, (uint8_t)tag, 1u, 0, slot};
    return v;
}

KTR_MAYBE_UNUSED static inline ktr_val_t v_payload(ktr_val_t s) { return *((const ktr_val_t *)s.ptr); }

KTR_MAYBE_UNUSED static ktr_val_t v_list(const ktr_val_t *xs, uint32_t n) {
    ktr_val_t *buf = n ? (ktr_val_t *)ktr_alloc((size_t)n * sizeof(ktr_val_t)) : NULL;
    if (n > 0u) ktr_memcpy(buf, xs, (size_t)n * sizeof(ktr_val_t));
    ktr_val_t v = {KTR_V_LIST, 0, n, 0, buf};
    return v;
}

typedef struct { ktr_val_t k; ktr_val_t v; } ktr_pair_t;
KTR_MAYBE_UNUSED static ktr_val_t v_map(const ktr_pair_t *ps, uint32_t n) {
    ktr_pair_t *buf = n ? (ktr_pair_t *)ktr_alloc((size_t)n * sizeof(ktr_pair_t)) : NULL;
    if (n > 0u) ktr_memcpy(buf, ps, (size_t)n * sizeof(ktr_pair_t));
    ktr_val_t v = {KTR_V_MAP, 0, n, 0, buf};
    return v;
}

KTR_MAYBE_UNUSED static inline ktr_val_t op_req(ktr_val_t ok) { if (!ok.i) ktr_fault(); return v_unit(); }

KTR_MAYBE_UNUSED static inline ktr_val_t op_add(ktr_val_t a, ktr_val_t b) {
    int64_t r; if (__builtin_add_overflow(a.i, b.i, &r)) ktr_fault(); return v_i64(r);
}
KTR_MAYBE_UNUSED static inline ktr_val_t op_sub(ktr_val_t a, ktr_val_t b) {
    int64_t r; if (__builtin_sub_overflow(a.i, b.i, &r)) ktr_fault(); return v_i64(r);
}
KTR_MAYBE_UNUSED static inline ktr_val_t op_mul(ktr_val_t a, ktr_val_t b) {
    int64_t r; if (__builtin_mul_overflow(a.i, b.i, &r)) ktr_fault(); return v_i64(r);
}
KTR_MAYBE_UNUSED static inline ktr_val_t op_div(ktr_val_t a, ktr_val_t b) {
    if (b.i == 0 || (a.i == (-9223372036854775807LL - 1LL) && b.i == -1)) ktr_fault();
    return v_i64(a.i / b.i);
}
KTR_MAYBE_UNUSED static inline ktr_val_t op_mod(ktr_val_t a, ktr_val_t b) {
    if (b.i == 0 || (a.i == (-9223372036854775807LL - 1LL) && b.i == -1)) ktr_fault();
    return v_i64(a.i % b.i);
}
KTR_MAYBE_UNUSED static inline ktr_val_t op_neg(ktr_val_t a) {
    if (a.i == (-9223372036854775807LL - 1LL)) ktr_fault();
    return v_i64(-a.i);
}
KTR_MAYBE_UNUSED static inline ktr_val_t op_wadd(ktr_val_t a, ktr_val_t b) { return v_i64((int64_t)((uint64_t)a.i + (uint64_t)b.i)); }
KTR_MAYBE_UNUSED static inline ktr_val_t op_wsub(ktr_val_t a, ktr_val_t b) { return v_i64((int64_t)((uint64_t)a.i - (uint64_t)b.i)); }
KTR_MAYBE_UNUSED static inline ktr_val_t op_wmul(ktr_val_t a, ktr_val_t b) { return v_i64((int64_t)((uint64_t)a.i * (uint64_t)b.i)); }
KTR_MAYBE_UNUSED static inline ktr_val_t op_shl(ktr_val_t a, ktr_val_t b) { return v_i64((int64_t)((uint64_t)a.i << ((uint64_t)b.i & 63u))); }
KTR_MAYBE_UNUSED static inline ktr_val_t op_shr(ktr_val_t a, ktr_val_t b) { return v_i64(a.i >> ((uint64_t)b.i & 63u)); }
KTR_MAYBE_UNUSED static inline ktr_val_t op_ushr(ktr_val_t a, ktr_val_t b) { return v_i64((int64_t)((uint64_t)a.i >> ((uint64_t)b.i & 63u))); }

KTR_MAYBE_UNUSED static int v_cmp(ktr_val_t a, ktr_val_t b) {
    if (a.kind != b.kind) return a.kind < b.kind ? -1 : 1;
    switch (a.kind) {
        case KTR_V_UNIT: return 0;
        case KTR_V_BOOL: case KTR_V_I64: return a.i < b.i ? -1 : (a.i > b.i ? 1 : 0);
        case KTR_V_BYTES: case KTR_V_STR: {
            uint32_t n = a.len < b.len ? a.len : b.len;
            const uint8_t *pa = (const uint8_t *)a.ptr, *pb = (const uint8_t *)b.ptr;
            for (uint32_t i = 0; i < n; i++) if (pa[i] != pb[i]) return pa[i] < pb[i] ? -1 : 1;
            return a.len < b.len ? -1 : (a.len > b.len ? 1 : 0);
        }
        case KTR_V_TUP: case KTR_V_LIST: {
            uint32_t n = a.len < b.len ? a.len : b.len;
            const ktr_val_t *pa = (const ktr_val_t *)a.ptr, *pb = (const ktr_val_t *)b.ptr;
            for (uint32_t i = 0; i < n; i++) { int c = v_cmp(pa[i], pb[i]); if (c) return c; }
            return a.len < b.len ? -1 : (a.len > b.len ? 1 : 0);
        }
        case KTR_V_SUM:
            return a.tag != b.tag ? (a.tag < b.tag ? -1 : 1) : v_cmp(v_payload(a), v_payload(b));
        case KTR_V_MAP: {
            uint32_t n = a.len < b.len ? a.len : b.len;
            const ktr_pair_t *pa = (const ktr_pair_t *)a.ptr, *pb = (const ktr_pair_t *)b.ptr;
            for (uint32_t i = 0; i < n; i++) {
                int ck = v_cmp(pa[i].k, pb[i].k); if (ck) return ck;
                int cv = v_cmp(pa[i].v, pb[i].v); if (cv) return cv;
            }
            return a.len < b.len ? -1 : (a.len > b.len ? 1 : 0);
        }
        default: return 0;
    }
}

KTR_MAYBE_UNUSED static ktr_val_t op_bcat(ktr_val_t a, ktr_val_t b) {
    uint32_t n = a.len + b.len;
    uint8_t *buf = (uint8_t *)ktr_alloc(n ? n : 1u);
    if (a.len) ktr_memcpy(buf, a.ptr, a.len);
    if (b.len) ktr_memcpy(buf + a.len, b.ptr, b.len);
    return v_bytes(buf, n);
}
KTR_MAYBE_UNUSED static ktr_val_t op_scat(ktr_val_t a, ktr_val_t b) {
    ktr_val_t r = op_bcat(a, b); r.kind = KTR_V_STR; return r;
}
KTR_MAYBE_UNUSED static ktr_val_t op_bslice(ktr_val_t b, ktr_val_t lo, ktr_val_t hi) {
    if (lo.i < 0 || hi.i < lo.i || hi.i > (int64_t)b.len) return v_inj(0u, v_unit());
    return v_inj(1u, v_bytes(((const uint8_t *)b.ptr) + lo.i, (uint32_t)(hi.i - lo.i)));
}
KTR_MAYBE_UNUSED static int valid_utf8(const uint8_t *p, uint32_t n) {
    uint32_t i = 0u;
    while (i < n) {
        uint8_t c = p[i];
        if (c < 0x80u) { i += 1u; }
        else if ((c & 0xE0u) == 0xC0u && c >= 0xC2u && i + 1u < n && (p[i+1u] & 0xC0u) == 0x80u) { i += 2u; }
        else if ((c & 0xF0u) == 0xE0u && i + 2u < n && (p[i+1u] & 0xC0u) == 0x80u && (p[i+2u] & 0xC0u) == 0x80u) {
            if ((c == 0xE0u && p[i+1u] < 0xA0u) || (c == 0xEDu && p[i+1u] >= 0xA0u)) return 0;
            i += 3u;
        } else if ((c & 0xF8u) == 0xF0u && c <= 0xF4u && i + 3u < n && (p[i+1u] & 0xC0u) == 0x80u && (p[i+2u] & 0xC0u) == 0x80u && (p[i+3u] & 0xC0u) == 0x80u) {
            if ((c == 0xF0u && p[i+1u] < 0x90u) || (c == 0xF4u && p[i+1u] >= 0x90u)) return 0;
            i += 4u;
        } else return 0;
    }
    return 1;
}
KTR_MAYBE_UNUSED static ktr_val_t op_b2s(ktr_val_t b) {
    if (!valid_utf8((const uint8_t *)b.ptr, b.len)) return v_inj(0u, v_unit());
    return v_inj(1u, v_str((const char *)b.ptr, b.len));
}
KTR_MAYBE_UNUSED static ktr_val_t op_sslice(ktr_val_t s, ktr_val_t lo, ktr_val_t hi) {
    if (lo.i < 0 || hi.i < lo.i || hi.i > (int64_t)s.len) return v_inj(0u, v_unit());
    const uint8_t *p = ((const uint8_t *)s.ptr) + lo.i;
    uint32_t len = (uint32_t)(hi.i - lo.i);
    if (!valid_utf8(p, len)) return v_inj(0u, v_unit());
    return v_inj(1u, v_str((const char *)p, len));
}
KTR_MAYBE_UNUSED static ktr_val_t op_bat(ktr_val_t b, ktr_val_t i) {
    if (i.i < 0 || i.i >= (int64_t)b.len) return v_inj(0u, v_unit());
    return v_inj(1u, v_i64((int64_t)((const uint8_t *)b.ptr)[i.i]));
}
KTR_MAYBE_UNUSED static ktr_val_t op_lpush(ktr_val_t xs, ktr_val_t v) {
    ktr_val_t *buf = (ktr_val_t *)ktr_alloc((size_t)(xs.len + 1u) * sizeof(ktr_val_t));
    if (xs.len) ktr_memcpy(buf, xs.ptr, (size_t)xs.len * sizeof(ktr_val_t));
    buf[xs.len] = v;
    ktr_val_t r = {KTR_V_LIST, 0, xs.len + 1u, 0, buf};
    return r;
}
KTR_MAYBE_UNUSED static ktr_val_t op_lget(ktr_val_t xs, ktr_val_t i) {
    if (i.i < 0 || i.i >= (int64_t)xs.len) return v_inj(0u, v_unit());
    return v_inj(1u, ((const ktr_val_t *)xs.ptr)[i.i]);
}
KTR_MAYBE_UNUSED static ktr_val_t op_lset(ktr_val_t xs, ktr_val_t i, ktr_val_t v) {
    if (i.i < 0 || i.i >= (int64_t)xs.len) return v_inj(0u, v_unit());
    ktr_val_t *buf = (ktr_val_t *)ktr_alloc((size_t)xs.len * sizeof(ktr_val_t));
    ktr_memcpy(buf, xs.ptr, (size_t)xs.len * sizeof(ktr_val_t));
    buf[i.i] = v;
    ktr_val_t r = {KTR_V_LIST, 0, xs.len, 0, buf};
    return v_inj(1u, r);
}
KTR_MAYBE_UNUSED static ktr_val_t op_mget(ktr_val_t m, ktr_val_t k) {
    const ktr_pair_t *ps = (const ktr_pair_t *)m.ptr;
    for (uint32_t i = 0; i < m.len; i++) {
        int c = v_cmp(ps[i].k, k);
        if (c == 0) return v_inj(1u, ps[i].v);
        if (c > 0) break;
    }
    return v_inj(0u, v_unit());
}
KTR_MAYBE_UNUSED static ktr_val_t op_mput(ktr_val_t m, ktr_val_t k, ktr_val_t v) {
    const ktr_pair_t *ps = (const ktr_pair_t *)m.ptr;
    ktr_pair_t *buf = (ktr_pair_t *)ktr_alloc((size_t)(m.len + 1u) * sizeof(ktr_pair_t));
    uint32_t out_n = 0u; int put = 0;
    for (uint32_t i = 0; i < m.len; i++) {
        int c = v_cmp(ps[i].k, k);
        if (!put && c == 0) { buf[out_n++] = (ktr_pair_t){k, v}; put = 1; }
        else if (!put && c > 0) { buf[out_n++] = (ktr_pair_t){k, v}; buf[out_n++] = ps[i]; put = 1; }
        else buf[out_n++] = ps[i];
    }
    if (!put) buf[out_n++] = (ktr_pair_t){k, v};
    ktr_val_t r = {KTR_V_MAP, 0, out_n, 0, buf};
    return r;
}
KTR_MAYBE_UNUSED static ktr_val_t op_mdel(ktr_val_t m, ktr_val_t k) {
    const ktr_pair_t *ps = (const ktr_pair_t *)m.ptr;
    ktr_pair_t *buf = m.len ? (ktr_pair_t *)ktr_alloc((size_t)m.len * sizeof(ktr_pair_t)) : NULL;
    uint32_t out_n = 0u;
    for (uint32_t i = 0; i < m.len; i++) if (v_cmp(ps[i].k, k) != 0) buf[out_n++] = ps[i];
    ktr_val_t r = {KTR_V_MAP, 0, out_n, 0, buf};
    return r;
}
KTR_MAYBE_UNUSED static ktr_val_t op_mkeys(ktr_val_t m) {
    const ktr_pair_t *ps = (const ktr_pair_t *)m.ptr;
    ktr_val_t *buf = m.len ? (ktr_val_t *)ktr_alloc((size_t)m.len * sizeof(ktr_val_t)) : NULL;
    for (uint32_t i = 0; i < m.len; i++) buf[i] = ps[i].k;
    ktr_val_t r = {KTR_V_LIST, 0, m.len, 0, buf};
    return r;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n0(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n1(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2);
KTR_MAYBE_UNUSED static ktr_val_t bf_n2(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n3(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2);
KTR_MAYBE_UNUSED static ktr_val_t bf_n4(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n5(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n6(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7, ktr_val_t a8, ktr_val_t a9, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n7(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3);
KTR_MAYBE_UNUSED static ktr_val_t bf_n8(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n9(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n10(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n11(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n12(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n13(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n14(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n15(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n16(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2);
KTR_MAYBE_UNUSED static ktr_val_t bf_n17(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5);
KTR_MAYBE_UNUSED static ktr_val_t bf_n18(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n19(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n20(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2);
KTR_MAYBE_UNUSED static ktr_val_t bf_n21(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n22(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7, ktr_val_t a8, ktr_val_t a9, ktr_val_t a10, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n23(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n24(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2);
KTR_MAYBE_UNUSED static ktr_val_t bf_n25(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n26(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n27(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n28(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n29(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n30(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n31(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n32(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n33(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2);
KTR_MAYBE_UNUSED static ktr_val_t bf_n34(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n35(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n36(ktr_val_t a0, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n37(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n38(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3);
KTR_MAYBE_UNUSED static ktr_val_t bf_n39(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n40(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n41(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n42(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n43(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n44(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n45(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n46(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2);
KTR_MAYBE_UNUSED static ktr_val_t bf_n47(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n48(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n49(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n50(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7, ktr_val_t a8, ktr_val_t a9);
KTR_MAYBE_UNUSED static ktr_val_t bf_n51(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n52(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7, ktr_val_t a8, ktr_val_t a9, ktr_val_t a10, ktr_val_t a11, ktr_val_t a12, ktr_val_t a13, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n53(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n54(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4);
KTR_MAYBE_UNUSED static ktr_val_t bf_n55(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n56(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n57(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6);
KTR_MAYBE_UNUSED static ktr_val_t bf_n58(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n59(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n60(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n61(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n62(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n63(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n64(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n65(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n66(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n67(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n68(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n69(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n70(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2);
KTR_MAYBE_UNUSED static ktr_val_t bf_n71(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n72(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2);
KTR_MAYBE_UNUSED static ktr_val_t bf_n73(void);
KTR_MAYBE_UNUSED static ktr_val_t bf_n74(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4);
KTR_MAYBE_UNUSED static ktr_val_t bf_n75(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n76(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n77(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n78(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n79(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n80(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n81(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n82(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n83(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2);
KTR_MAYBE_UNUSED static ktr_val_t bf_n84(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2);
KTR_MAYBE_UNUSED static ktr_val_t bf_n85(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n86(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n87(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n88(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n89(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n90(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n91(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3);
KTR_MAYBE_UNUSED static ktr_val_t bf_n92(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n93(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3);
KTR_MAYBE_UNUSED static ktr_val_t bf_n94(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n95(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6);
KTR_MAYBE_UNUSED static ktr_val_t bf_n96(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n97(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n98(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n99(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n100(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n101(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n102(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n103(ktr_val_t a0, ktr_val_t a1, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n104(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n105(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3);
KTR_MAYBE_UNUSED static ktr_val_t bf_n106(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n107(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7, ktr_val_t a8, ktr_val_t a9, ktr_val_t a10, ktr_val_t a11, ktr_val_t a12, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n108(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n109(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n110(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n111(ktr_val_t a0, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n112(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n113(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n114(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n115(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n116(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n117(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n118(void);
KTR_MAYBE_UNUSED static ktr_val_t bf_n119(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n120(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n121(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n122(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n123(void);
KTR_MAYBE_UNUSED static ktr_val_t bf_n124(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3);
KTR_MAYBE_UNUSED static ktr_val_t bf_n125(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n126(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7, ktr_val_t a8, ktr_val_t a9, ktr_val_t a10, ktr_val_t a11);
KTR_MAYBE_UNUSED static ktr_val_t bf_n127(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n128(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n129(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2);
KTR_MAYBE_UNUSED static ktr_val_t bf_n130(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n131(void);
KTR_MAYBE_UNUSED static ktr_val_t bf_n132(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n133(void);
KTR_MAYBE_UNUSED static ktr_val_t bf_n134(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n135(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n136(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n137(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2);
KTR_MAYBE_UNUSED static ktr_val_t bf_n138(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n139(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7);
KTR_MAYBE_UNUSED static ktr_val_t bf_n140(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n141(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec);
KTR_MAYBE_UNUSED static ktr_val_t bf_n142(void);
KTR_MAYBE_UNUSED static ktr_val_t bf_n143(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n144(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n145(ktr_val_t a0);
KTR_MAYBE_UNUSED static ktr_val_t bf_n146(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2);
KTR_MAYBE_UNUSED static ktr_val_t bf_n147(ktr_val_t a0, ktr_val_t a1);
KTR_MAYBE_UNUSED static ktr_val_t bf_n148(ktr_val_t a0);

KTR_MAYBE_UNUSED static ktr_val_t bf_n0(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[37] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a0).i >= (v_i64(55296LL)).i);
    r[1] = v_bool((a0).i <= (v_i64(57343LL)).i);
    r[2] = v_bool(((r[0]).i != 0) && ((r[1]).i != 0));
    if ((r[2]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[3] = v_str("\163\165\162\162\157\147\141\164\145\040\151\156\040\112\123\117\116\040\163\164\162\151\156\147", 24u);
    r[4] = v_inj(0u, r[3]);
    { ktr_val_t _t0 = r[4]; bp[0] = _t0; goto BODY_B12; }
BODY_B2: ;
    r[5] = v_bool((a0).i < (v_i64(128LL)).i);
    if ((r[5]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[6] = bf_n90(a0);
    { ktr_val_t _t0 = r[6]; bp[0] = _t0; goto BODY_B8; }
BODY_B4: ;
    r[7] = v_bool((a0).i < (v_i64(2048LL)).i);
    if ((r[7]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[8] = op_ushr(a0, v_i64(6LL));
    r[9] = v_i64((v_i64(192LL)).i | (r[8]).i);
    r[10] = bf_n90(r[9]);
    r[11] = v_i64((a0).i & (v_i64(63LL)).i);
    r[12] = v_i64((v_i64(128LL)).i | (r[11]).i);
    r[13] = bf_n90(r[12]);
    r[14] = op_bcat(r[10], r[13]);
    { ktr_val_t _t0 = r[14]; bp[0] = _t0; goto BODY_B7; }
BODY_B6: ;
    r[15] = op_ushr(a0, v_i64(12LL));
    r[16] = v_i64((v_i64(224LL)).i | (r[15]).i);
    r[17] = bf_n90(r[16]);
    r[18] = op_ushr(a0, v_i64(6LL));
    r[19] = v_i64((r[18]).i & (v_i64(63LL)).i);
    r[20] = v_i64((v_i64(128LL)).i | (r[19]).i);
    r[21] = bf_n90(r[20]);
    r[22] = op_bcat(r[17], r[21]);
    r[23] = v_i64((a0).i & (v_i64(63LL)).i);
    r[24] = v_i64((v_i64(128LL)).i | (r[23]).i);
    r[25] = bf_n90(r[24]);
    r[26] = op_bcat(r[22], r[25]);
    { ktr_val_t _t0 = r[26]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[27] = bp[0];
    { ktr_val_t _t0 = r[27]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[28] = bp[0];
    r[29] = op_b2s(r[28]);
    { ktr_val_t _sv = r[29]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B9; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B10; }
    default: ktr_fault(); } }
BODY_B9: ;
    r[30] = bp[0];
    r[31] = v_str("\151\156\166\141\154\151\144\040\125\124\106\055\070\040\145\163\143\141\160\145", 20u);
    r[32] = v_inj(0u, r[31]);
    { ktr_val_t _t0 = r[32]; bp[0] = _t0; goto BODY_B11; }
BODY_B10: ;
    r[33] = bp[0];
    r[34] = v_inj(1u, r[33]);
    { ktr_val_t _t0 = r[34]; bp[0] = _t0; goto BODY_B11; }
BODY_B11: ;
    r[35] = bp[0];
    { ktr_val_t _t0 = r[35]; bp[0] = _t0; goto BODY_B12; }
BODY_B12: ;
    r[36] = bp[0];
    BODY_out = r[36]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n1(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[33] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = op_wadd(a1, v_i64(4LL));
    r[1] = v_bool((r[0]).i > (a2).i);
    if ((r[1]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[2] = v_str("\164\162\165\156\143\141\164\145\144\040\165\156\151\143\157\144\145\040\145\163\143\141\160\145", 24u);
    r[3] = v_inj(0u, r[2]);
    { ktr_val_t _t0 = r[3]; bp[0] = _t0; goto BODY_B6; }
BODY_B2: ;
    r[4] = bf_n106(a0, a1);
    r[5] = bf_n4(r[4]);
    r[6] = op_wadd(a1, v_i64(1LL));
    r[7] = bf_n106(a0, r[6]);
    r[8] = bf_n4(r[7]);
    r[9] = op_wadd(a1, v_i64(2LL));
    r[10] = bf_n106(a0, r[9]);
    r[11] = bf_n4(r[10]);
    r[12] = op_wadd(a1, v_i64(3LL));
    r[13] = bf_n106(a0, r[12]);
    r[14] = bf_n4(r[13]);
    r[15] = v_bool((r[5]).i < (v_i64(0LL)).i);
    r[16] = v_bool((r[8]).i < (v_i64(0LL)).i);
    r[17] = v_bool(((r[15]).i != 0) || ((r[16]).i != 0));
    r[18] = v_bool((r[11]).i < (v_i64(0LL)).i);
    r[19] = v_bool(((r[17]).i != 0) || ((r[18]).i != 0));
    r[20] = v_bool((r[14]).i < (v_i64(0LL)).i);
    r[21] = v_bool(((r[19]).i != 0) || ((r[20]).i != 0));
    if ((r[21]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[22] = v_str("\151\156\166\141\154\151\144\040\150\145\170\040\151\156\040\165\156\151\143\157\144\145\040\145\163\143\141\160\145", 29u);
    r[23] = v_inj(0u, r[22]);
    { ktr_val_t _t0 = r[23]; bp[0] = _t0; goto BODY_B5; }
BODY_B4: ;
    r[24] = op_shl(r[5], v_i64(12LL));
    r[25] = op_shl(r[8], v_i64(8LL));
    r[26] = v_i64((r[24]).i | (r[25]).i);
    r[27] = op_shl(r[11], v_i64(4LL));
    r[28] = v_i64((r[27]).i | (r[14]).i);
    r[29] = v_i64((r[26]).i | (r[28]).i);
    r[30] = v_inj(1u, r[29]);
    { ktr_val_t _t0 = r[30]; bp[0] = _t0; goto BODY_B5; }
BODY_B5: ;
    r[31] = bp[0];
    { ktr_val_t _t0 = r[31]; bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[32] = bp[0];
    BODY_out = r[32]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n2(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[15] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a0).i >= (v_i64(0LL)).i);
    r[1] = v_bool((a0).i < (v_i64(10LL)).i);
    r[2] = v_bool(((r[0]).i != 0) && ((r[1]).i != 0));
    if ((r[2]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[3] = bf_n39(a0);
    { ktr_val_t _t0 = r[3]; bp[0] = _t0; goto BODY_B9; }
BODY_B2: ;
    r[4] = v_bool(v_cmp(a0, v_i64(-9223372036854775807LL - 1LL)) == 0);
    if ((r[4]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[5] = v_str("\055\071\062\062\063\063\067\062\060\063\066\070\065\064\067\067\065\070\060\070", 20u);
    { ktr_val_t _t0 = r[5]; bp[0] = _t0; goto BODY_B8; }
BODY_B4: ;
    r[6] = v_bool((a0).i < (v_i64(0LL)).i);
    if ((r[6]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[7] = v_str("\055", 1u);
    r[8] = op_wsub(v_i64(0LL), a0);
    r[9] = bf_n36(r[8], 0LL, 0);
    r[10] = op_scat(r[7], r[9]);
    { ktr_val_t _t0 = r[10]; bp[0] = _t0; goto BODY_B7; }
BODY_B6: ;
    r[11] = bf_n36(a0, 0LL, 0);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[12] = bp[0];
    { ktr_val_t _t0 = r[12]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[13] = bp[0];
    { ktr_val_t _t0 = r[13]; bp[0] = _t0; goto BODY_B9; }
BODY_B9: ;
    r[14] = bp[0];
    BODY_out = r[14]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n3(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[32] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i >= (v_i64(0LL)).i);
    r[1] = v_bool((a2).i <= (v_i64(4LL)).i);
    r[2] = v_bool(((r[0]).i != 0) && ((r[1]).i != 0));
    if ((r[2]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[3] = v_tup((const ktr_val_t[]){v_i64(0LL), a1}, 2u);
    r[4] = v_inj(1u, r[3]);
    { ktr_val_t _t0 = r[4]; bp[0] = _t0; goto BODY_B17; }
BODY_B2: ;
    r[5] = v_bool(v_cmp(a2, v_i64(16LL)) == 0);
    r[6] = v_bool(v_cmp(a2, v_i64(17LL)) == 0);
    r[7] = v_bool(((r[5]).i != 0) || ((r[6]).i != 0));
    if ((r[7]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[8] = bf_n81(a0, a1);
    { ktr_val_t _sv = r[8]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B4: ;
    r[9] = v_bool(v_cmp(a2, v_i64(18LL)) == 0);
    if ((r[9]).i != 0)
    { goto BODY_B10; }
    else
    { goto BODY_B11; }
BODY_B5: ;
    r[10] = v_inj(0u, bp[0]);
    BODY_out = r[10]; goto BODY_EXIT;
BODY_B6: ;
    r[11] = bp[0];
    r[12] = v_proj(r[11], 0u);
    r[13] = op_wsub(a2, v_i64(15LL));
    r[14] = v_bool((r[12]).i >= (r[13]).i);
    r[15] = v_bool((r[12]).i <= (v_i64(255LL)).i);
    r[16] = v_bool(((r[14]).i != 0) && ((r[15]).i != 0));
    if ((r[16]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    r[17] = v_inj(1u, r[11]);
    { ktr_val_t _t0 = r[17]; bp[0] = _t0; goto BODY_B9; }
BODY_B8: ;
    r[18] = v_str("\164\171\160\145\040\141\162\151\164\171", 10u);
    r[19] = v_inj(0u, r[18]);
    { ktr_val_t _t0 = r[19]; bp[0] = _t0; goto BODY_B9; }
BODY_B9: ;
    r[20] = bp[0];
    { ktr_val_t _t0 = r[20]; bp[0] = _t0; goto BODY_B16; }
BODY_B10: ;
    r[21] = v_tup((const ktr_val_t[]){v_i64(1LL), a1}, 2u);
    r[22] = v_inj(1u, r[21]);
    { ktr_val_t _t0 = r[22]; bp[0] = _t0; goto BODY_B15; }
BODY_B11: ;
    r[23] = v_bool(v_cmp(a2, v_i64(19LL)) == 0);
    if ((r[23]).i != 0)
    { goto BODY_B12; }
    else
    { goto BODY_B13; }
BODY_B12: ;
    r[24] = v_tup((const ktr_val_t[]){v_i64(2LL), a1}, 2u);
    r[25] = v_inj(1u, r[24]);
    { ktr_val_t _t0 = r[25]; bp[0] = _t0; goto BODY_B14; }
BODY_B13: ;
    r[26] = v_str("\142\141\144\040\164\171\160\145", 8u);
    r[27] = v_inj(0u, r[26]);
    { ktr_val_t _t0 = r[27]; bp[0] = _t0; goto BODY_B14; }
BODY_B14: ;
    r[28] = bp[0];
    { ktr_val_t _t0 = r[28]; bp[0] = _t0; goto BODY_B15; }
BODY_B15: ;
    r[29] = bp[0];
    { ktr_val_t _t0 = r[29]; bp[0] = _t0; goto BODY_B16; }
BODY_B16: ;
    r[30] = bp[0];
    { ktr_val_t _t0 = r[30]; bp[0] = _t0; goto BODY_B17; }
BODY_B17: ;
    r[31] = bp[0];
    BODY_out = r[31]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n4(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[17] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a0).i >= (v_i64(48LL)).i);
    r[1] = v_bool((a0).i <= (v_i64(57LL)).i);
    r[2] = v_bool(((r[0]).i != 0) && ((r[1]).i != 0));
    if ((r[2]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[3] = op_wsub(a0, v_i64(48LL));
    { ktr_val_t _t0 = r[3]; bp[0] = _t0; goto BODY_B9; }
BODY_B2: ;
    r[4] = v_bool((a0).i >= (v_i64(97LL)).i);
    r[5] = v_bool((a0).i <= (v_i64(102LL)).i);
    r[6] = v_bool(((r[4]).i != 0) && ((r[5]).i != 0));
    if ((r[6]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[7] = op_wsub(a0, v_i64(97LL));
    r[8] = op_wadd(r[7], v_i64(10LL));
    { ktr_val_t _t0 = r[8]; bp[0] = _t0; goto BODY_B8; }
BODY_B4: ;
    r[9] = v_bool((a0).i >= (v_i64(65LL)).i);
    r[10] = v_bool((a0).i <= (v_i64(70LL)).i);
    r[11] = v_bool(((r[9]).i != 0) && ((r[10]).i != 0));
    if ((r[11]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[12] = op_wsub(a0, v_i64(65LL));
    r[13] = op_wadd(r[12], v_i64(10LL));
    { ktr_val_t _t0 = r[13]; bp[0] = _t0; goto BODY_B7; }
BODY_B6: ;
    { ktr_val_t _t0 = v_i64(-1LL); bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[14] = bp[0];
    { ktr_val_t _t0 = r[14]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[15] = bp[0];
    { ktr_val_t _t0 = r[15]; bp[0] = _t0; goto BODY_B9; }
BODY_B9: ;
    r[16] = bp[0];
    BODY_out = r[16]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n5(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[2] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = op_ushr(a0, v_i64(32LL));
    r[1] = v_i64((r[0]).i & (v_i64(4294967295LL)).i);
    BODY_out = r[1]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n6(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7, ktr_val_t a8, ktr_val_t a9, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    (void)a8;
    (void)a9;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a3, a2);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[46] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i >= (a3).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_tup((const ktr_val_t[]){a6, a1, a9}, 3u);
    r[2] = v_inj(1u, r[1]);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B17; }
BODY_B2: ;
    r[3] = v_i64((int64_t)(a4).len);
    r[4] = bf_n24(a0, a1, r[3]);
    { ktr_val_t _sv = r[4]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[5] = v_inj(0u, bp[0]);
    BODY_out = r[5]; goto BODY_EXIT;
BODY_B4: ;
    r[6] = bp[0];
    r[7] = v_proj(r[6], 0u);
    r[8] = op_lget(a4, r[7]);
    { ktr_val_t _sv = r[8]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B5: ;
    r[9] = v_str("", 0u);
    { ktr_val_t _t0 = r[9]; bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[10] = bp[0];
    r[11] = v_proj(r[6], 1u);
    r[12] = bf_n56(a0, r[11]);
    { ktr_val_t _sv = r[12]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B7; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B8; }
    default: ktr_fault(); } }
BODY_B7: ;
    r[13] = v_inj(0u, bp[0]);
    BODY_out = r[13]; goto BODY_EXIT;
BODY_B8: ;
    r[14] = bp[0];
    r[15] = v_proj(r[14], 0u);
    r[16] = v_proj(r[14], 1u);
    r[17] = op_mget(a5, r[15]);
    { ktr_val_t _sv = r[17]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B9; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B10; }
    default: ktr_fault(); } }
BODY_B9: ;
    { ktr_val_t _t0 = v_i64(-1LL); bp[0] = _t0; goto BODY_B10; }
BODY_B10: ;
    r[18] = bp[0];
    r[19] = v_bool((r[18]).i < (v_i64(0LL)).i);
    if ((r[19]).i != 0)
    { goto BODY_B11; }
    else
    { goto BODY_B12; }
BODY_B11: ;
    r[20] = v_str("\165\156\153\156\157\167\156\040\141\154\151\141\163\040\164\141\162\147\145\164", 20u);
    r[21] = v_inj(0u, r[20]);
    { ktr_val_t _t0 = r[21]; bp[0] = _t0; goto BODY_B16; }
BODY_B12: ;
    r[22] = bf_n31(a7, r[10]);
    r[23] = v_bool(!(r[22]).i);
    r[24] = v_bool(((a8).i != 0) && ((r[23]).i != 0));
    if ((r[24]).i != 0)
    { goto BODY_B13; }
    else
    { goto BODY_B14; }
BODY_B13: ;
    r[25] = v_str("\165\156\163\157\162\164\145\144\040\141\154\151\141\163\145\163", 16u);
    r[26] = v_inj(0u, r[25]);
    { ktr_val_t _t0 = r[26]; bp[0] = _t0; goto BODY_B15; }
BODY_B14: ;
    r[27] = bf_n2(a1);
    r[28] = v_str("\040\141\154\151\141\163\040", 7u);
    r[29] = bf_n25(r[10]);
    r[30] = v_str("\040\075\040", 3u);
    r[31] = bf_n2(r[18]);
    r[32] = v_str("\012", 1u);
    r[33] = op_scat(r[31], r[32]);
    r[34] = op_scat(r[30], r[33]);
    r[35] = op_scat(r[29], r[34]);
    r[36] = op_scat(r[28], r[35]);
    r[37] = op_scat(r[27], r[36]);
    r[38] = op_wadd(a2, v_i64(1LL));
    r[39] = v_tup((const ktr_val_t[]){r[10], r[15]}, 2u);
    r[40] = op_lpush(a6, r[39]);
    r[41] = bf_n14(a9, r[37]);
    r[42] = bf_n6(a0, r[16], r[38], a3, a4, a5, r[40], r[10], v_bool(1), r[41], fdec, 1);
    { ktr_val_t _t0 = r[42]; bp[0] = _t0; goto BODY_B15; }
BODY_B15: ;
    r[43] = bp[0];
    { ktr_val_t _t0 = r[43]; bp[0] = _t0; goto BODY_B16; }
BODY_B16: ;
    r[44] = bp[0];
    { ktr_val_t _t0 = r[44]; bp[0] = _t0; goto BODY_B17; }
BODY_B17: ;
    r[45] = bp[0];
    BODY_out = r[45]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n7(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[14] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a3).i < (a1).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = bf_n106(a0, a3);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B9; }
BODY_B2: ;
    r[2] = v_bool(v_cmp(a3, a1) == 0);
    if ((r[2]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    { ktr_val_t _t0 = v_i64(128LL); bp[0] = _t0; goto BODY_B8; }
BODY_B4: ;
    r[3] = op_wsub(a2, v_i64(8LL));
    r[4] = v_bool((a3).i < (r[3]).i);
    if ((r[4]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B7; }
BODY_B6: ;
    r[5] = op_shl(a1, v_i64(3LL));
    r[6] = op_wsub(a2, v_i64(1LL));
    r[7] = op_wsub(r[6], a3);
    r[8] = op_shl(r[7], v_i64(3LL));
    r[9] = op_ushr(r[5], r[8]);
    r[10] = v_i64((r[9]).i & (v_i64(255LL)).i);
    { ktr_val_t _t0 = r[10]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[11] = bp[0];
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[12] = bp[0];
    { ktr_val_t _t0 = r[12]; bp[0] = _t0; goto BODY_B9; }
BODY_B9: ;
    r[13] = bp[0];
    BODY_out = r[13]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n8(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a3, a2);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[40] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i >= (a3).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_tup((const ktr_val_t[]){a4, a1, a5}, 3u);
    r[2] = v_inj(1u, r[1]);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B9; }
BODY_B2: ;
    r[3] = bf_n21(a0, a1);
    { ktr_val_t _sv = r[3]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[4] = v_inj(0u, bp[0]);
    BODY_out = r[4]; goto BODY_EXIT;
BODY_B4: ;
    r[5] = bp[0];
    r[6] = v_proj(r[5], 0u);
    r[7] = v_proj(r[5], 1u);
    r[8] = bf_n3(a0, r[7], r[6]);
    { ktr_val_t _sv = r[8]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B5: ;
    r[9] = v_inj(0u, bp[0]);
    BODY_out = r[9]; goto BODY_EXIT;
BODY_B6: ;
    r[10] = bp[0];
    r[11] = v_proj(r[10], 1u);
    r[12] = v_proj(r[10], 0u);
    r[13] = v_list(NULL, 0u);
    r[14] = bf_n78(a0, r[11], r[12], a2, r[13], 0LL, 0);
    { ktr_val_t _sv = r[14]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B7; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B8; }
    default: ktr_fault(); } }
BODY_B7: ;
    r[15] = v_inj(0u, bp[0]);
    BODY_out = r[15]; goto BODY_EXIT;
BODY_B8: ;
    r[16] = bp[0];
    r[17] = v_proj(r[16], 0u);
    r[18] = v_proj(r[16], 1u);
    r[19] = bf_n2(a1);
    r[20] = v_str("\040\124", 2u);
    r[21] = bf_n2(a2);
    r[22] = v_str("\040\164\141\147\075", 5u);
    r[23] = bf_n2(r[6]);
    r[24] = v_str("\040", 1u);
    r[25] = bf_n148(r[17]);
    r[26] = v_str("\012", 1u);
    r[27] = op_scat(r[25], r[26]);
    r[28] = op_scat(r[24], r[27]);
    r[29] = op_scat(r[23], r[28]);
    r[30] = op_scat(r[22], r[29]);
    r[31] = op_scat(r[21], r[30]);
    r[32] = op_scat(r[20], r[31]);
    r[33] = op_scat(r[19], r[32]);
    r[34] = op_wadd(a2, v_i64(1LL));
    r[35] = v_tup((const ktr_val_t[]){r[6], r[17]}, 2u);
    r[36] = op_lpush(a4, r[35]);
    r[37] = bf_n14(a5, r[33]);
    r[38] = bf_n8(a0, r[18], r[34], a3, r[36], r[37], fdec, 1);
    { ktr_val_t _t0 = r[38]; bp[0] = _t0; goto BODY_B9; }
BODY_B9: ;
    r[39] = bp[0];
    BODY_out = r[39]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n9(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(v_i64(5LL), a2);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[31] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i >= (v_i64(5LL)).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_str("\142\141\144\040\125\114\105\102", 8u);
    r[2] = v_inj(0u, r[1]);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B14; }
BODY_B2: ;
    r[3] = bf_n21(a0, a1);
    { ktr_val_t _sv = r[3]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[4] = v_inj(0u, bp[0]);
    BODY_out = r[4]; goto BODY_EXIT;
BODY_B4: ;
    r[5] = bp[0];
    r[6] = v_proj(r[5], 0u);
    r[7] = v_proj(r[5], 1u);
    r[8] = v_bool(v_cmp(a2, v_i64(4LL)) == 0);
    r[9] = v_bool((r[6]).i >= (v_i64(16LL)).i);
    r[10] = v_bool(((r[8]).i != 0) && ((r[9]).i != 0));
    if ((r[10]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[11] = v_str("\125\114\105\102\040\157\166\145\162\146\154\157\167", 13u);
    r[12] = v_inj(0u, r[11]);
    { ktr_val_t _t0 = r[12]; bp[0] = _t0; goto BODY_B13; }
BODY_B6: ;
    r[13] = v_i64((r[6]).i & (v_i64(127LL)).i);
    r[14] = op_wmul(v_i64(7LL), a2);
    r[15] = op_shl(r[13], r[14]);
    r[16] = v_i64((a3).i | (r[15]).i);
    r[17] = v_bool((r[6]).i < (v_i64(128LL)).i);
    if ((r[17]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    r[18] = v_bool((a2).i > (v_i64(0LL)).i);
    r[19] = v_bool(v_cmp(r[6], v_i64(0LL)) == 0);
    r[20] = v_bool(((r[18]).i != 0) && ((r[19]).i != 0));
    if ((r[20]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B8: ;
    r[21] = op_wadd(a2, v_i64(1LL));
    r[22] = bf_n9(a0, r[7], r[21], r[16], fdec, 1);
    { ktr_val_t _t0 = r[22]; bp[0] = _t0; goto BODY_B12; }
BODY_B9: ;
    r[23] = v_str("\156\157\156\155\151\156\151\155\141\154\040\125\114\105\102", 15u);
    r[24] = v_inj(0u, r[23]);
    { ktr_val_t _t0 = r[24]; bp[0] = _t0; goto BODY_B11; }
BODY_B10: ;
    r[25] = v_tup((const ktr_val_t[]){r[16], r[7]}, 2u);
    r[26] = v_inj(1u, r[25]);
    { ktr_val_t _t0 = r[26]; bp[0] = _t0; goto BODY_B11; }
BODY_B11: ;
    r[27] = bp[0];
    { ktr_val_t _t0 = r[27]; bp[0] = _t0; goto BODY_B12; }
BODY_B12: ;
    r[28] = bp[0];
    { ktr_val_t _t0 = r[28]; bp[0] = _t0; goto BODY_B13; }
BODY_B13: ;
    r[29] = bp[0];
    { ktr_val_t _t0 = r[29]; bp[0] = _t0; goto BODY_B14; }
BODY_B14: ;
    r[30] = bp[0];
    BODY_out = r[30]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n10(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[42] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_B22; goto BODY_B23; goto BODY_B24; goto BODY_B25; goto BODY_B26; goto BODY_B27; goto BODY_B28; goto BODY_B29; goto BODY_B30; goto BODY_B31; goto BODY_B32; goto BODY_B33; goto BODY_B34; goto BODY_B35; goto BODY_B36; goto BODY_B37; goto BODY_B38; goto BODY_B39; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a0).i >= (v_i64(0LL)).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = bf_n2(a0);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B39; }
BODY_B2: ;
    r[2] = op_ushr(a0, v_i64(1LL));
    r[3] = v_i64((a0).i & (v_i64(1LL)).i);
    r[4] = v_bool((v_i64(10LL)).i > (v_i64(0LL)).i);
    if ((r[4]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[5] = op_div(r[2], v_i64(10LL));
    { ktr_val_t _t0 = r[5]; bp[0] = _t0; goto BODY_B11; }
BODY_B4: ;
    r[6] = v_bool((v_i64(10LL)).i < (v_i64(-1LL)).i);
    if ((r[6]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[7] = op_div(r[2], v_i64(10LL));
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B11; }
BODY_B6: ;
    r[8] = v_bool(v_cmp(v_i64(10LL), v_i64(0LL)) == 0);
    if ((r[8]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B11; }
BODY_B8: ;
    r[9] = v_bool((r[2]).i > (v_i64(-9223372036854775807LL - 1LL)).i);
    if ((r[9]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    r[10] = op_sub(v_i64(0LL), r[2]);
    { ktr_val_t _t0 = r[10]; bp[0] = _t0; goto BODY_B11; }
BODY_B10: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B11; }
BODY_B11: ;
    r[11] = bp[0];
    r[12] = v_bool((v_i64(10LL)).i > (v_i64(0LL)).i);
    if ((r[12]).i != 0)
    { goto BODY_B12; }
    else
    { goto BODY_B13; }
BODY_B12: ;
    r[13] = op_mod(r[2], v_i64(10LL));
    { ktr_val_t _t0 = r[13]; bp[0] = _t0; goto BODY_B20; }
BODY_B13: ;
    r[14] = v_bool((v_i64(10LL)).i < (v_i64(-1LL)).i);
    if ((r[14]).i != 0)
    { goto BODY_B14; }
    else
    { goto BODY_B15; }
BODY_B14: ;
    r[15] = op_mod(r[2], v_i64(10LL));
    { ktr_val_t _t0 = r[15]; bp[0] = _t0; goto BODY_B20; }
BODY_B15: ;
    r[16] = v_bool(v_cmp(v_i64(10LL), v_i64(0LL)) == 0);
    if ((r[16]).i != 0)
    { goto BODY_B16; }
    else
    { goto BODY_B17; }
BODY_B16: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B20; }
BODY_B17: ;
    r[17] = v_bool((r[2]).i > (v_i64(-9223372036854775807LL - 1LL)).i);
    if ((r[17]).i != 0)
    { goto BODY_B18; }
    else
    { goto BODY_B19; }
BODY_B18: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B20; }
BODY_B19: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B20; }
BODY_B20: ;
    r[18] = bp[0];
    r[19] = op_wmul(v_i64(2LL), r[18]);
    r[20] = op_wadd(r[19], r[3]);
    r[21] = op_wmul(v_i64(2LL), r[11]);
    r[22] = v_bool((v_i64(10LL)).i > (v_i64(0LL)).i);
    if ((r[22]).i != 0)
    { goto BODY_B21; }
    else
    { goto BODY_B22; }
BODY_B21: ;
    r[23] = op_div(r[20], v_i64(10LL));
    { ktr_val_t _t0 = r[23]; bp[0] = _t0; goto BODY_B29; }
BODY_B22: ;
    r[24] = v_bool((v_i64(10LL)).i < (v_i64(-1LL)).i);
    if ((r[24]).i != 0)
    { goto BODY_B23; }
    else
    { goto BODY_B24; }
BODY_B23: ;
    r[25] = op_div(r[20], v_i64(10LL));
    { ktr_val_t _t0 = r[25]; bp[0] = _t0; goto BODY_B29; }
BODY_B24: ;
    r[26] = v_bool(v_cmp(v_i64(10LL), v_i64(0LL)) == 0);
    if ((r[26]).i != 0)
    { goto BODY_B25; }
    else
    { goto BODY_B26; }
BODY_B25: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B29; }
BODY_B26: ;
    r[27] = v_bool((r[20]).i > (v_i64(-9223372036854775807LL - 1LL)).i);
    if ((r[27]).i != 0)
    { goto BODY_B27; }
    else
    { goto BODY_B28; }
BODY_B27: ;
    r[28] = op_sub(v_i64(0LL), r[20]);
    { ktr_val_t _t0 = r[28]; bp[0] = _t0; goto BODY_B29; }
BODY_B28: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B29; }
BODY_B29: ;
    r[29] = bp[0];
    r[30] = op_wadd(r[21], r[29]);
    r[31] = v_bool((v_i64(10LL)).i > (v_i64(0LL)).i);
    if ((r[31]).i != 0)
    { goto BODY_B30; }
    else
    { goto BODY_B31; }
BODY_B30: ;
    r[32] = op_mod(r[20], v_i64(10LL));
    { ktr_val_t _t0 = r[32]; bp[0] = _t0; goto BODY_B38; }
BODY_B31: ;
    r[33] = v_bool((v_i64(10LL)).i < (v_i64(-1LL)).i);
    if ((r[33]).i != 0)
    { goto BODY_B32; }
    else
    { goto BODY_B33; }
BODY_B32: ;
    r[34] = op_mod(r[20], v_i64(10LL));
    { ktr_val_t _t0 = r[34]; bp[0] = _t0; goto BODY_B38; }
BODY_B33: ;
    r[35] = v_bool(v_cmp(v_i64(10LL), v_i64(0LL)) == 0);
    if ((r[35]).i != 0)
    { goto BODY_B34; }
    else
    { goto BODY_B35; }
BODY_B34: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B38; }
BODY_B35: ;
    r[36] = v_bool((r[20]).i > (v_i64(-9223372036854775807LL - 1LL)).i);
    if ((r[36]).i != 0)
    { goto BODY_B36; }
    else
    { goto BODY_B37; }
BODY_B36: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B38; }
BODY_B37: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B38; }
BODY_B38: ;
    r[37] = bp[0];
    r[38] = bf_n2(r[30]);
    r[39] = bf_n39(r[37]);
    r[40] = op_scat(r[38], r[39]);
    { ktr_val_t _t0 = r[40]; bp[0] = _t0; goto BODY_B39; }
BODY_B39: ;
    r[41] = bp[0];
    BODY_out = r[41]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n11(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[14] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i >= (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_str("", 0u);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B6; }
BODY_B2: ;
    r[2] = op_wadd(a1, v_i64(1LL));
    r[3] = v_bool(v_cmp(r[2], a2) == 0);
    if ((r[3]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[4] = bf_n106(a0, a1);
    r[5] = bf_n132(r[4]);
    { ktr_val_t _t0 = r[5]; bp[0] = _t0; goto BODY_B5; }
BODY_B4: ;
    r[6] = op_wsub(a2, a1);
    r[7] = op_ushr(r[6], v_i64(1LL));
    r[8] = op_wadd(a1, r[7]);
    r[9] = bf_n11(a0, a1, r[8], fdec, 1);
    r[10] = bf_n11(a0, r[8], a2, fdec, 1);
    r[11] = op_scat(r[9], r[10]);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B5; }
BODY_B5: ;
    r[12] = bp[0];
    { ktr_val_t _t0 = r[12]; bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[13] = bp[0];
    BODY_out = r[13]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n12(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a3, a2);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[20] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i >= (a3).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_inj(1u, a1);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B12; }
BODY_B2: ;
    r[2] = bf_n56(a0, a1);
    { ktr_val_t _sv = r[2]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[3] = v_inj(0u, bp[0]);
    BODY_out = r[3]; goto BODY_EXIT;
BODY_B4: ;
    r[4] = bp[0];
    r[5] = v_proj(r[4], 0u);
    r[6] = op_mget(a4, r[5]);
    { ktr_val_t _sv = r[6]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B5: ;
    { ktr_val_t _t0 = v_i64(-1LL); bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[7] = bp[0];
    r[8] = v_bool((r[7]).i < (v_i64(0LL)).i);
    if ((r[8]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    r[9] = v_str("\165\156\153\156\157\167\156\040\143\145\162\164\151\146\151\143\141\164\145\040\164\141\162\147\145\164", 26u);
    r[10] = v_inj(0u, r[9]);
    { ktr_val_t _t0 = r[10]; bp[0] = _t0; goto BODY_B11; }
BODY_B8: ;
    r[11] = v_proj(r[4], 1u);
    r[12] = bf_n121(a0, r[11]);
    { ktr_val_t _sv = r[12]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B9; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B10; }
    default: ktr_fault(); } }
BODY_B9: ;
    r[13] = v_inj(0u, bp[0]);
    BODY_out = r[13]; goto BODY_EXIT;
BODY_B10: ;
    r[14] = bp[0];
    r[15] = v_proj(r[14], 1u);
    r[16] = op_wadd(a2, v_i64(1LL));
    r[17] = bf_n12(a0, r[15], r[16], a3, a4, fdec, 1);
    { ktr_val_t _t0 = r[17]; bp[0] = _t0; goto BODY_B11; }
BODY_B11: ;
    r[18] = bp[0];
    { ktr_val_t _t0 = r[18]; bp[0] = _t0; goto BODY_B12; }
BODY_B12: ;
    r[19] = bp[0];
    BODY_out = r[19]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n13(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[4] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a0).i < (v_i64(0LL)).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B6; }
BODY_B2: ;
    r[1] = v_bool((a0).i >= (a1).i);
    if ((r[1]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B5; }
BODY_B4: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B5; }
BODY_B5: ;
    r[2] = bp[0];
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[3] = bp[0];
    BODY_out = r[3]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n14(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[10] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_proj(a0, 0u);
    r[1] = v_proj(a0, 1u);
    r[2] = op_lpush(r[1], a1);
    r[3] = v_i64((int64_t)(r[2]).len);
    r[4] = v_bool((r[3]).i >= (v_i64(64LL)).i);
    if ((r[4]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[5] = op_lpush(r[0], r[2]);
    r[6] = v_list(NULL, 0u);
    r[7] = v_tup((const ktr_val_t[]){r[5], r[6]}, 2u);
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[8] = v_tup((const ktr_val_t[]){r[0], r[2]}, 2u);
    { ktr_val_t _t0 = r[8]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[9] = bp[0];
    BODY_out = r[9]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n15(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[7] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n81(a0, a1);
    { ktr_val_t _sv = r[0]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B1; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B2; }
    default: ktr_fault(); } }
BODY_B1: ;
    r[1] = v_inj(0u, bp[0]);
    BODY_out = r[1]; goto BODY_EXIT;
BODY_B2: ;
    r[2] = bp[0];
    r[3] = v_proj(r[2], 1u);
    r[4] = v_proj(r[2], 0u);
    r[5] = v_list(NULL, 0u);
    r[6] = bf_n45(a0, r[3], r[4], r[5], 0LL, 0);
    BODY_out = r[6]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n16(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[35] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n141(a0, a1, a2, 0LL, 0);
    r[1] = v_bool((r[0]).i >= (a2).i);
    if ((r[1]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[2] = v_str("\165\156\145\170\160\145\143\164\145\144\040\105\117\106\040\151\156\040\151\156\160\165\164", 23u);
    r[3] = v_inj(0u, r[2]);
    { ktr_val_t _t0 = r[3]; bp[0] = _t0; goto BODY_B21; }
BODY_B2: ;
    r[4] = bf_n106(a0, r[0]);
    r[5] = v_bool(v_cmp(r[4], v_i64(45LL)) == 0);
    if ((r[5]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[6] = op_wadd(r[0], v_i64(1LL));
    { ktr_val_t _t0 = r[6]; bp[0] = _t0; goto BODY_B5; }
BODY_B4: ;
    { ktr_val_t _t0 = r[0]; bp[0] = _t0; goto BODY_B5; }
BODY_B5: ;
    r[7] = bp[0];
    r[8] = v_bool((r[7]).i >= (a2).i);
    if ((r[8]).i != 0)
    { goto BODY_B6; }
    else
    { goto BODY_B7; }
BODY_B6: ;
    r[9] = v_str("\165\156\145\170\160\145\143\164\145\144\040\105\117\106\040\151\156\040\156\165\155\142\145\162", 24u);
    r[10] = v_inj(0u, r[9]);
    { ktr_val_t _t0 = r[10]; bp[0] = _t0; goto BODY_B20; }
BODY_B7: ;
    r[11] = bf_n106(a0, r[7]);
    r[12] = v_bool(v_cmp(r[11], v_i64(48LL)) == 0);
    if ((r[12]).i != 0)
    { goto BODY_B8; }
    else
    { goto BODY_B9; }
BODY_B8: ;
    r[13] = op_wadd(r[7], v_i64(1LL));
    r[14] = v_bool((r[13]).i < (a2).i);
    if ((r[14]).i != 0)
    { goto BODY_B10; }
    else
    { goto BODY_B11; }
BODY_B9: ;
    r[15] = v_bool((r[11]).i >= (v_i64(49LL)).i);
    r[16] = v_bool((r[11]).i <= (v_i64(57LL)).i);
    r[17] = v_bool(((r[15]).i != 0) && ((r[16]).i != 0));
    if ((r[17]).i != 0)
    { goto BODY_B16; }
    else
    { goto BODY_B17; }
BODY_B10: ;
    r[18] = bf_n106(a0, r[13]);
    { ktr_val_t _t0 = r[18]; bp[0] = _t0; goto BODY_B12; }
BODY_B11: ;
    { ktr_val_t _t0 = v_i64(-1LL); bp[0] = _t0; goto BODY_B12; }
BODY_B12: ;
    r[19] = bp[0];
    r[20] = v_bool((r[19]).i >= (v_i64(48LL)).i);
    r[21] = v_bool((r[19]).i <= (v_i64(57LL)).i);
    r[22] = v_bool(((r[20]).i != 0) && ((r[21]).i != 0));
    if ((r[22]).i != 0)
    { goto BODY_B13; }
    else
    { goto BODY_B14; }
BODY_B13: ;
    r[23] = v_str("\154\145\141\144\151\156\147\040\172\145\162\157\040\151\156\040\112\123\117\116\040\151\156\164\145\147\145\162", 28u);
    r[24] = v_inj(0u, r[23]);
    { ktr_val_t _t0 = r[24]; bp[0] = _t0; goto BODY_B15; }
BODY_B14: ;
    r[25] = v_tup((const ktr_val_t[]){v_i64(0LL), r[13]}, 2u);
    r[26] = v_inj(1u, r[25]);
    { ktr_val_t _t0 = r[26]; bp[0] = _t0; goto BODY_B15; }
BODY_B15: ;
    r[27] = bp[0];
    { ktr_val_t _t0 = r[27]; bp[0] = _t0; goto BODY_B19; }
BODY_B16: ;
    r[28] = bf_n67(a0, r[7], a2, r[5], v_i64(0LL), v_bool(0), 0LL, 0);
    { ktr_val_t _t0 = r[28]; bp[0] = _t0; goto BODY_B18; }
BODY_B17: ;
    r[29] = v_str("\151\156\166\141\154\151\144\040\112\123\117\116\040\151\156\164\145\147\145\162", 20u);
    r[30] = v_inj(0u, r[29]);
    { ktr_val_t _t0 = r[30]; bp[0] = _t0; goto BODY_B18; }
BODY_B18: ;
    r[31] = bp[0];
    { ktr_val_t _t0 = r[31]; bp[0] = _t0; goto BODY_B19; }
BODY_B19: ;
    r[32] = bp[0];
    { ktr_val_t _t0 = r[32]; bp[0] = _t0; goto BODY_B20; }
BODY_B20: ;
    r[33] = bp[0];
    { ktr_val_t _t0 = r[33]; bp[0] = _t0; goto BODY_B21; }
BODY_B21: ;
    r[34] = bp[0];
    BODY_out = r[34]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n17(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[67] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n104(a0, a1);
    { ktr_val_t _sv = r[0]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B1; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B2; }
    default: ktr_fault(); } }
BODY_B1: ;
    r[1] = v_inj(0u, bp[0]);
    BODY_out = r[1]; goto BODY_EXIT;
BODY_B2: ;
    r[2] = bp[0];
    r[3] = v_proj(r[2], 0u);
    r[4] = v_proj(r[2], 1u);
    r[5] = bf_n21(a0, r[4]);
    { ktr_val_t _sv = r[5]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[6] = v_inj(0u, bp[0]);
    BODY_out = r[6]; goto BODY_EXIT;
BODY_B4: ;
    r[7] = bp[0];
    r[8] = v_proj(r[7], 0u);
    r[9] = v_proj(r[7], 1u);
    r[10] = bf_n76(r[8]);
    r[11] = v_bool((r[10]).i >= (v_i64(0LL)).i);
    if ((r[11]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[12] = v_list(NULL, 0u);
    r[13] = bf_n45(a0, r[9], r[10], r[12], 0LL, 0);
    { ktr_val_t _sv = r[13]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B7; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B8; }
    default: ktr_fault(); } }
BODY_B6: ;
    r[14] = bf_n57(a0, r[9], r[8], a1, a2, a3, a4);
    { ktr_val_t _sv = r[14]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B9; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B10; }
    default: ktr_fault(); } }
BODY_B7: ;
    r[15] = v_inj(0u, bp[0]);
    BODY_out = r[15]; goto BODY_EXIT;
BODY_B8: ;
    r[16] = bp[0];
    r[17] = v_bytes((const uint8_t*)"", 0u);
    r[18] = v_proj(r[16], 0u);
    r[19] = v_proj(r[16], 1u);
    r[20] = v_tup((const ktr_val_t[]){v_i64(0LL), v_i64(0LL), r[17], r[18], r[19]}, 5u);
    { ktr_val_t _t0 = r[20]; bp[0] = _t0; goto BODY_B11; }
BODY_B9: ;
    r[21] = v_inj(0u, bp[0]);
    BODY_out = r[21]; goto BODY_EXIT;
BODY_B10: ;
    r[22] = bp[0];
    { ktr_val_t _t0 = r[22]; bp[0] = _t0; goto BODY_B11; }
BODY_B11: ;
    r[23] = bp[0];
    r[24] = v_proj(r[23], 0u);
    r[25] = v_proj(r[23], 1u);
    r[26] = v_proj(r[23], 2u);
    r[27] = v_proj(r[23], 3u);
    r[28] = v_proj(r[23], 4u);
    r[29] = v_i64((int64_t)(r[26]).len);
    r[30] = v_bool(v_cmp(r[29], v_i64(32LL)) == 0);
    if ((r[30]).i != 0)
    { goto BODY_B12; }
    else
    { goto BODY_B13; }
BODY_B12: ;
    r[31] = bf_n94(r[26]);
    { ktr_val_t _t0 = r[31]; bp[0] = _t0; goto BODY_B14; }
BODY_B13: ;
    r[32] = v_str("", 0u);
    { ktr_val_t _t0 = r[32]; bp[0] = _t0; goto BODY_B14; }
BODY_B14: ;
    r[33] = bp[0];
    r[34] = v_str("\040\040", 2u);
    r[35] = bf_n2(a1);
    r[36] = v_str("\040\045", 2u);
    r[37] = bf_n2(r[3]);
    r[38] = v_str("\040", 1u);
    r[39] = bf_n26(r[8]);
    r[40] = v_str("\040\170\075", 3u);
    r[41] = bf_n2(r[24]);
    r[42] = v_str("\040\171\075", 3u);
    r[43] = bf_n2(r[25]);
    r[44] = v_str("\040", 1u);
    r[45] = v_str("\040", 1u);
    r[46] = bf_n61(r[27]);
    r[47] = v_str("\012", 1u);
    r[48] = op_scat(r[46], r[47]);
    r[49] = op_scat(r[45], r[48]);
    r[50] = op_scat(r[33], r[49]);
    r[51] = op_scat(r[44], r[50]);
    r[52] = op_scat(r[43], r[51]);
    r[53] = op_scat(r[42], r[52]);
    r[54] = op_scat(r[41], r[53]);
    r[55] = op_scat(r[40], r[54]);
    r[56] = op_scat(r[39], r[55]);
    r[57] = op_scat(r[38], r[56]);
    r[58] = op_scat(r[37], r[57]);
    r[59] = op_scat(r[36], r[58]);
    r[60] = op_scat(r[35], r[59]);
    r[61] = op_scat(r[34], r[60]);
    r[62] = v_tup((const ktr_val_t[]){a1, r[3], r[8], r[24], r[25], r[26], r[27]}, 7u);
    r[63] = bf_n14(a5, r[61]);
    r[64] = v_bool(v_cmp(r[8], v_i64(127LL)) == 0);
    r[65] = v_tup((const ktr_val_t[]){r[62], r[28], r[63], r[64]}, 4u);
    r[66] = v_inj(1u, r[65]);
    BODY_out = r[66]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n18(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[15] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n21(a0, a1);
    { ktr_val_t _sv = r[0]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B1; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B2; }
    default: ktr_fault(); } }
BODY_B1: ;
    r[1] = v_inj(0u, bp[0]);
    BODY_out = r[1]; goto BODY_EXIT;
BODY_B2: ;
    r[2] = bp[0];
    r[3] = v_proj(r[2], 0u);
    r[4] = v_bool(v_cmp(r[3], v_i64(0LL)) == 0);
    if ((r[4]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[5] = v_proj(r[2], 1u);
    r[6] = v_tup((const ktr_val_t[]){v_bool(0), r[5]}, 2u);
    r[7] = v_inj(1u, r[6]);
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B7; }
BODY_B4: ;
    r[8] = v_bool(v_cmp(r[3], v_i64(1LL)) == 0);
    if ((r[8]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[9] = v_proj(r[2], 1u);
    r[10] = v_tup((const ktr_val_t[]){v_bool(1), r[9]}, 2u);
    r[11] = v_inj(1u, r[10]);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B7; }
BODY_B6: ;
    r[12] = v_str("\151\156\166\141\154\151\144\040\160\162\145\163\145\156\143\145\040\142\151\164", 20u);
    r[13] = v_inj(0u, r[12]);
    { ktr_val_t _t0 = r[13]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[14] = bp[0];
    BODY_out = r[14]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n19(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[15] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i >= (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_str("", 0u);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B8; }
BODY_B2: ;
    r[2] = op_wadd(a1, v_i64(1LL));
    r[3] = v_bool(v_cmp(r[2], a2) == 0);
    if ((r[3]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[4] = op_lget(a0, a1);
    { ktr_val_t _sv = r[4]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B4: ;
    r[5] = op_wsub(a2, a1);
    r[6] = op_ushr(r[5], v_i64(1LL));
    r[7] = op_wadd(a1, r[6]);
    r[8] = bf_n19(a0, a1, r[7], fdec, 1);
    r[9] = bf_n19(a0, r[7], a2, fdec, 1);
    r[10] = op_scat(r[8], r[9]);
    { ktr_val_t _t0 = r[10]; bp[0] = _t0; goto BODY_B7; }
BODY_B5: ;
    r[11] = v_str("", 0u);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[12] = bp[0];
    { ktr_val_t _t0 = r[12]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[13] = bp[0];
    { ktr_val_t _t0 = r[13]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[14] = bp[0];
    BODY_out = r[14]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n20(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[51] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_B22; goto BODY_B23; goto BODY_B24; goto BODY_B25; goto BODY_B26; goto BODY_B27; goto BODY_B28; goto BODY_B29; goto BODY_B30; goto BODY_B31; goto BODY_B32; goto BODY_B33; goto BODY_B34; goto BODY_B35; goto BODY_B36; goto BODY_B37; goto BODY_B38; goto BODY_B39; goto BODY_B40; goto BODY_B41; goto BODY_B42; goto BODY_B43; goto BODY_B44; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool(v_cmp(a0, v_i64(16LL)) == 0);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = op_wadd(a1, a2);
    r[2] = v_i64((a1).i ^ (r[1]).i);
    r[3] = v_i64((a2).i ^ (r[1]).i);
    r[4] = v_i64((r[2]).i & (r[3]).i);
    r[5] = v_bool((r[4]).i < (v_i64(0LL)).i);
    if ((r[5]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B2: ;
    r[6] = v_bool(v_cmp(a0, v_i64(17LL)) == 0);
    if ((r[6]).i != 0)
    { goto BODY_B6; }
    else
    { goto BODY_B7; }
BODY_B3: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B5; }
BODY_B4: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B5; }
BODY_B5: ;
    r[7] = bp[0];
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B44; }
BODY_B6: ;
    r[8] = op_wsub(a1, a2);
    r[9] = v_i64((a1).i ^ (a2).i);
    r[10] = v_i64((a1).i ^ (r[8]).i);
    r[11] = v_i64((r[9]).i & (r[10]).i);
    r[12] = v_bool((r[11]).i < (v_i64(0LL)).i);
    if ((r[12]).i != 0)
    { goto BODY_B8; }
    else
    { goto BODY_B9; }
BODY_B7: ;
    r[13] = v_bool(v_cmp(a0, v_i64(18LL)) == 0);
    if ((r[13]).i != 0)
    { goto BODY_B11; }
    else
    { goto BODY_B12; }
BODY_B8: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B10; }
BODY_B9: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B10; }
BODY_B10: ;
    r[14] = bp[0];
    { ktr_val_t _t0 = r[14]; bp[0] = _t0; goto BODY_B44; }
BODY_B11: ;
    r[15] = v_bool(v_cmp(a1, v_i64(0LL)) == 0);
    r[16] = v_bool(v_cmp(a2, v_i64(0LL)) == 0);
    r[17] = v_bool(((r[15]).i != 0) || ((r[16]).i != 0));
    if ((r[17]).i != 0)
    { goto BODY_B13; }
    else
    { goto BODY_B14; }
BODY_B12: ;
    r[18] = v_bool(v_cmp(a0, v_i64(19LL)) == 0);
    r[19] = v_bool(v_cmp(a0, v_i64(20LL)) == 0);
    r[20] = v_bool(((r[18]).i != 0) || ((r[19]).i != 0));
    if ((r[20]).i != 0)
    { goto BODY_B31; }
    else
    { goto BODY_B32; }
BODY_B13: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B30; }
BODY_B14: ;
    r[21] = v_bool(v_cmp(a1, v_i64(-9223372036854775807LL - 1LL)) == 0);
    r[22] = v_bool(v_cmp(a2, v_i64(-1LL)) == 0);
    r[23] = v_bool(((r[21]).i != 0) && ((r[22]).i != 0));
    r[24] = v_bool(v_cmp(a1, v_i64(-1LL)) == 0);
    r[25] = v_bool(v_cmp(a2, v_i64(-9223372036854775807LL - 1LL)) == 0);
    r[26] = v_bool(((r[24]).i != 0) && ((r[25]).i != 0));
    r[27] = v_bool(((r[23]).i != 0) || ((r[26]).i != 0));
    if ((r[27]).i != 0)
    { goto BODY_B15; }
    else
    { goto BODY_B16; }
BODY_B15: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B29; }
BODY_B16: ;
    r[28] = op_wmul(a1, a2);
    r[29] = v_bool((a2).i > (v_i64(0LL)).i);
    if ((r[29]).i != 0)
    { goto BODY_B17; }
    else
    { goto BODY_B18; }
BODY_B17: ;
    r[30] = op_div(r[28], a2);
    { ktr_val_t _t0 = r[30]; bp[0] = _t0; goto BODY_B25; }
BODY_B18: ;
    r[31] = v_bool((a2).i < (v_i64(-1LL)).i);
    if ((r[31]).i != 0)
    { goto BODY_B19; }
    else
    { goto BODY_B20; }
BODY_B19: ;
    r[32] = op_div(r[28], a2);
    { ktr_val_t _t0 = r[32]; bp[0] = _t0; goto BODY_B25; }
BODY_B20: ;
    r[33] = v_bool(v_cmp(a2, v_i64(0LL)) == 0);
    if ((r[33]).i != 0)
    { goto BODY_B21; }
    else
    { goto BODY_B22; }
BODY_B21: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B25; }
BODY_B22: ;
    r[34] = v_bool((r[28]).i > (v_i64(-9223372036854775807LL - 1LL)).i);
    if ((r[34]).i != 0)
    { goto BODY_B23; }
    else
    { goto BODY_B24; }
BODY_B23: ;
    r[35] = op_sub(v_i64(0LL), r[28]);
    { ktr_val_t _t0 = r[35]; bp[0] = _t0; goto BODY_B25; }
BODY_B24: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B25; }
BODY_B25: ;
    r[36] = bp[0];
    r[37] = v_bool(v_cmp(r[36], a1) != 0);
    if ((r[37]).i != 0)
    { goto BODY_B26; }
    else
    { goto BODY_B27; }
BODY_B26: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B28; }
BODY_B27: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B28; }
BODY_B28: ;
    r[38] = bp[0];
    { ktr_val_t _t0 = r[38]; bp[0] = _t0; goto BODY_B29; }
BODY_B29: ;
    r[39] = bp[0];
    { ktr_val_t _t0 = r[39]; bp[0] = _t0; goto BODY_B30; }
BODY_B30: ;
    r[40] = bp[0];
    { ktr_val_t _t0 = r[40]; bp[0] = _t0; goto BODY_B44; }
BODY_B31: ;
    r[41] = v_bool(v_cmp(a2, v_i64(0LL)) == 0);
    if ((r[41]).i != 0)
    { goto BODY_B33; }
    else
    { goto BODY_B34; }
BODY_B32: ;
    r[42] = v_bool(v_cmp(a0, v_i64(21LL)) == 0);
    if ((r[42]).i != 0)
    { goto BODY_B39; }
    else
    { goto BODY_B40; }
BODY_B33: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B38; }
BODY_B34: ;
    r[43] = v_bool(v_cmp(a1, v_i64(-9223372036854775807LL - 1LL)) == 0);
    r[44] = v_bool(v_cmp(a2, v_i64(-1LL)) == 0);
    r[45] = v_bool(((r[43]).i != 0) && ((r[44]).i != 0));
    if ((r[45]).i != 0)
    { goto BODY_B35; }
    else
    { goto BODY_B36; }
BODY_B35: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B37; }
BODY_B36: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B37; }
BODY_B37: ;
    r[46] = bp[0];
    { ktr_val_t _t0 = r[46]; bp[0] = _t0; goto BODY_B38; }
BODY_B38: ;
    r[47] = bp[0];
    { ktr_val_t _t0 = r[47]; bp[0] = _t0; goto BODY_B44; }
BODY_B39: ;
    r[48] = v_bool(v_cmp(a1, v_i64(-9223372036854775807LL - 1LL)) == 0);
    if ((r[48]).i != 0)
    { goto BODY_B41; }
    else
    { goto BODY_B42; }
BODY_B40: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B44; }
BODY_B41: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B43; }
BODY_B42: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B43; }
BODY_B43: ;
    r[49] = bp[0];
    { ktr_val_t _t0 = r[49]; bp[0] = _t0; goto BODY_B44; }
BODY_B44: ;
    r[50] = bp[0];
    BODY_out = r[50]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n21(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[11] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((int64_t)(a0).len);
    r[1] = v_bool((a1).i >= (r[0]).i);
    if ((r[1]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[2] = v_str("\164\162\165\156\143\141\164\145\144\040\141\164\040", 13u);
    r[3] = bf_n2(a1);
    r[4] = op_scat(r[2], r[3]);
    r[5] = v_inj(0u, r[4]);
    { ktr_val_t _t0 = r[5]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[6] = bf_n106(a0, a1);
    r[7] = op_wadd(a1, v_i64(1LL));
    r[8] = v_tup((const ktr_val_t[]){r[6], r[7]}, 2u);
    r[9] = v_inj(1u, r[8]);
    { ktr_val_t _t0 = r[9]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[10] = bp[0];
    BODY_out = r[10]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n22(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7, ktr_val_t a8, ktr_val_t a9, ktr_val_t a10, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    (void)a8;
    (void)a9;
    (void)a10;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, v_i64(0LL));
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[24] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i <= (v_i64(0LL)).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_tup((const ktr_val_t[]){a6, a7, a8, a1, a9, a10}, 6u);
    r[2] = v_inj(1u, r[1]);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B13; }
BODY_B2: ;
    r[3] = bf_n17(a0, a1, a3, a4, a5, a9);
    { ktr_val_t _sv = r[3]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[4] = v_inj(0u, bp[0]);
    BODY_out = r[4]; goto BODY_EXIT;
BODY_B4: ;
    r[5] = bp[0];
    r[6] = v_proj(r[5], 0u);
    r[7] = v_proj(r[5], 1u);
    r[8] = v_proj(r[5], 2u);
    r[9] = v_proj(r[5], 3u);
    r[10] = v_proj(r[6], 1u);
    r[11] = op_mget(a7, r[10]);
    { ktr_val_t _sv = r[11]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B5: ;
    { ktr_val_t _t0 = v_bool(0); bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[12] = bp[0];
    if ((r[12]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    r[13] = v_str("\162\145\160\145\141\164\145\144\040\162\145\147\151\163\164\145\162", 17u);
    r[14] = v_inj(0u, r[13]);
    { ktr_val_t _t0 = r[14]; bp[0] = _t0; goto BODY_B12; }
BODY_B8: ;
    r[15] = op_mput(a7, r[10], v_bool(1));
    r[16] = v_bool((r[10]).i > (a8).i);
    if ((r[16]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    { ktr_val_t _t0 = r[10]; bp[0] = _t0; goto BODY_B11; }
BODY_B10: ;
    { ktr_val_t _t0 = a8; bp[0] = _t0; goto BODY_B11; }
BODY_B11: ;
    r[17] = bp[0];
    r[18] = op_wsub(a2, v_i64(1LL));
    r[19] = op_lpush(a6, r[6]);
    r[20] = v_bool(((a10).i != 0) || ((r[9]).i != 0));
    r[21] = bf_n22(a0, r[7], r[18], a3, a4, a5, r[19], r[15], r[17], r[8], r[20], fdec, 1);
    { ktr_val_t _t0 = r[21]; bp[0] = _t0; goto BODY_B12; }
BODY_B12: ;
    r[22] = bp[0];
    { ktr_val_t _t0 = r[22]; bp[0] = _t0; goto BODY_B13; }
BODY_B13: ;
    r[23] = bp[0];
    BODY_out = r[23]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n23(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a3, a2);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[47] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_B22; goto BODY_B23; goto BODY_B24; goto BODY_B25; goto BODY_B26; goto BODY_B27; goto BODY_B28; goto BODY_B29; goto BODY_B30; goto BODY_B31; goto BODY_B32; goto BODY_B33; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i >= (a3).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = a4; bp[0] = _t0; goto BODY_B33; }
BODY_B2: ;
    r[1] = bf_n106(a1, a2);
    r[2] = v_bool((r[1]).i < (v_i64(128LL)).i);
    if ((r[2]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[3] = v_bool(v_cmp(r[1], v_i64(8LL)) == 0);
    if ((r[3]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B4: ;
    r[4] = bf_n147(a1, a2);
    r[5] = v_proj(r[4], 1u);
    r[6] = v_bool((r[5]).i < (v_i64(1LL)).i);
    if ((r[6]).i != 0)
    { goto BODY_B26; }
    else
    { goto BODY_B27; }
BODY_B5: ;
    r[7] = v_str("\134\142", 2u);
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B25; }
BODY_B6: ;
    r[8] = v_bool(v_cmp(r[1], v_i64(9LL)) == 0);
    if ((r[8]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    r[9] = v_str("\134\164", 2u);
    { ktr_val_t _t0 = r[9]; bp[0] = _t0; goto BODY_B25; }
BODY_B8: ;
    r[10] = v_bool(v_cmp(r[1], v_i64(10LL)) == 0);
    if ((r[10]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    r[11] = v_str("\134\156", 2u);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B25; }
BODY_B10: ;
    r[12] = v_bool(v_cmp(r[1], v_i64(12LL)) == 0);
    if ((r[12]).i != 0)
    { goto BODY_B11; }
    else
    { goto BODY_B12; }
BODY_B11: ;
    r[13] = v_str("\134\146", 2u);
    { ktr_val_t _t0 = r[13]; bp[0] = _t0; goto BODY_B25; }
BODY_B12: ;
    r[14] = v_bool(v_cmp(r[1], v_i64(13LL)) == 0);
    if ((r[14]).i != 0)
    { goto BODY_B13; }
    else
    { goto BODY_B14; }
BODY_B13: ;
    r[15] = v_str("\134\162", 2u);
    { ktr_val_t _t0 = r[15]; bp[0] = _t0; goto BODY_B25; }
BODY_B14: ;
    r[16] = v_bool(v_cmp(r[1], v_i64(34LL)) == 0);
    if ((r[16]).i != 0)
    { goto BODY_B15; }
    else
    { goto BODY_B16; }
BODY_B15: ;
    r[17] = v_str("\134\042", 2u);
    { ktr_val_t _t0 = r[17]; bp[0] = _t0; goto BODY_B25; }
BODY_B16: ;
    r[18] = v_bool(v_cmp(r[1], v_i64(92LL)) == 0);
    if ((r[18]).i != 0)
    { goto BODY_B17; }
    else
    { goto BODY_B18; }
BODY_B17: ;
    r[19] = v_str("\134\134", 2u);
    { ktr_val_t _t0 = r[19]; bp[0] = _t0; goto BODY_B25; }
BODY_B18: ;
    r[20] = v_bool((r[1]).i < (v_i64(32LL)).i);
    if ((r[20]).i != 0)
    { goto BODY_B19; }
    else
    { goto BODY_B20; }
BODY_B19: ;
    r[21] = v_str("\134\165\060\060", 4u);
    r[22] = bf_n132(r[1]);
    r[23] = op_scat(r[21], r[22]);
    { ktr_val_t _t0 = r[23]; bp[0] = _t0; goto BODY_B24; }
BODY_B20: ;
    r[24] = op_wadd(a2, v_i64(1LL));
    r[25] = op_sslice(a0, a2, r[24]);
    { ktr_val_t _sv = r[25]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B21; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B22; }
    default: ktr_fault(); } }
BODY_B21: ;
    r[26] = bp[0];
    r[27] = v_str("", 0u);
    { ktr_val_t _t0 = r[27]; bp[0] = _t0; goto BODY_B23; }
BODY_B22: ;
    r[28] = bp[0];
    { ktr_val_t _t0 = r[28]; bp[0] = _t0; goto BODY_B23; }
BODY_B23: ;
    r[29] = bp[0];
    { ktr_val_t _t0 = r[29]; bp[0] = _t0; goto BODY_B24; }
BODY_B24: ;
    r[30] = bp[0];
    { ktr_val_t _t0 = r[30]; bp[0] = _t0; goto BODY_B25; }
BODY_B25: ;
    r[31] = bp[0];
    r[32] = op_wadd(a2, v_i64(1LL));
    r[33] = bf_n14(a4, r[31]);
    r[34] = bf_n23(a0, a1, r[32], a3, r[33], fdec, 1);
    { ktr_val_t _t0 = r[34]; bp[0] = _t0; goto BODY_B32; }
BODY_B26: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B28; }
BODY_B27: ;
    r[35] = v_proj(r[4], 1u);
    { ktr_val_t _t0 = r[35]; bp[0] = _t0; goto BODY_B28; }
BODY_B28: ;
    r[36] = bp[0];
    r[37] = op_wadd(a2, r[36]);
    r[38] = op_sslice(a0, a2, r[37]);
    { ktr_val_t _sv = r[38]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B29; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B30; }
    default: ktr_fault(); } }
BODY_B29: ;
    r[39] = bp[0];
    r[40] = v_str("", 0u);
    { ktr_val_t _t0 = r[40]; bp[0] = _t0; goto BODY_B31; }
BODY_B30: ;
    r[41] = bp[0];
    { ktr_val_t _t0 = r[41]; bp[0] = _t0; goto BODY_B31; }
BODY_B31: ;
    r[42] = bp[0];
    r[43] = bf_n14(a4, r[42]);
    r[44] = bf_n23(a0, a1, r[37], a3, r[43], fdec, 1);
    { ktr_val_t _t0 = r[44]; bp[0] = _t0; goto BODY_B32; }
BODY_B32: ;
    r[45] = bp[0];
    { ktr_val_t _t0 = r[45]; bp[0] = _t0; goto BODY_B33; }
BODY_B33: ;
    r[46] = bp[0];
    BODY_out = r[46]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n24(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[9] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n104(a0, a1);
    { ktr_val_t _sv = r[0]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B1; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B2; }
    default: ktr_fault(); } }
BODY_B1: ;
    r[1] = v_inj(0u, bp[0]);
    BODY_out = r[1]; goto BODY_EXIT;
BODY_B2: ;
    r[2] = bp[0];
    r[3] = v_proj(r[2], 0u);
    r[4] = v_bool((r[3]).i < (a2).i);
    if ((r[4]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[5] = v_inj(1u, r[2]);
    { ktr_val_t _t0 = r[5]; bp[0] = _t0; goto BODY_B5; }
BODY_B4: ;
    r[6] = v_str("\151\156\166\141\154\151\144\040\160\157\157\154\040\151\156\144\145\170", 18u);
    r[7] = v_inj(0u, r[6]);
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B5; }
BODY_B5: ;
    r[8] = bp[0];
    BODY_out = r[8]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n25(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[15] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bytes((const uint8_t*)(a0).ptr, (a0).len);
    r[1] = v_i64((int64_t)(r[0]).len);
    r[2] = bf_n51(r[0], v_i64(0LL), r[1], 0LL, 0);
    if ((r[2]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[3] = v_str("\042", 1u);
    r[4] = v_str("\042", 1u);
    r[5] = op_scat(a0, r[4]);
    r[6] = op_scat(r[3], r[5]);
    { ktr_val_t _t0 = r[6]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[7] = bf_n118();
    r[8] = v_str("\042", 1u);
    r[9] = bf_n14(r[7], r[8]);
    r[10] = bf_n114(a0, r[0], v_i64(0LL), r[1], r[9], 0LL, 0);
    r[11] = v_str("\042", 1u);
    r[12] = bf_n14(r[10], r[11]);
    r[13] = bf_n37(r[12]);
    { ktr_val_t _t0 = r[13]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[14] = bp[0];
    BODY_out = r[14]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n26(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[122] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_B22; goto BODY_B23; goto BODY_B24; goto BODY_B25; goto BODY_B26; goto BODY_B27; goto BODY_B28; goto BODY_B29; goto BODY_B30; goto BODY_B31; goto BODY_B32; goto BODY_B33; goto BODY_B34; goto BODY_B35; goto BODY_B36; goto BODY_B37; goto BODY_B38; goto BODY_B39; goto BODY_B40; goto BODY_B41; goto BODY_B42; goto BODY_B43; goto BODY_B44; goto BODY_B45; goto BODY_B46; goto BODY_B47; goto BODY_B48; goto BODY_B49; goto BODY_B50; goto BODY_B51; goto BODY_B52; goto BODY_B53; goto BODY_B54; goto BODY_B55; goto BODY_B56; goto BODY_B57; goto BODY_B58; goto BODY_B59; goto BODY_B60; goto BODY_B61; goto BODY_B62; goto BODY_B63; goto BODY_B64; goto BODY_B65; goto BODY_B66; goto BODY_B67; goto BODY_B68; goto BODY_B69; goto BODY_B70; goto BODY_B71; goto BODY_B72; goto BODY_B73; goto BODY_B74; goto BODY_B75; goto BODY_B76; goto BODY_B77; goto BODY_B78; goto BODY_B79; goto BODY_B80; goto BODY_B81; goto BODY_B82; goto BODY_B83; goto BODY_B84; goto BODY_B85; goto BODY_B86; goto BODY_B87; goto BODY_B88; goto BODY_B89; goto BODY_B90; goto BODY_B91; goto BODY_B92; goto BODY_B93; goto BODY_B94; goto BODY_B95; goto BODY_B96; goto BODY_B97; goto BODY_B98; goto BODY_B99; goto BODY_B100; goto BODY_B101; goto BODY_B102; goto BODY_B103; goto BODY_B104; goto BODY_B105; goto BODY_B106; goto BODY_B107; goto BODY_B108; goto BODY_B109; goto BODY_B110; goto BODY_B111; goto BODY_B112; goto BODY_B113; goto BODY_B114; goto BODY_B115; goto BODY_B116; goto BODY_B117; goto BODY_B118; goto BODY_B119; goto BODY_B120; goto BODY_B121; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool(v_cmp(a0, v_i64(1LL)) == 0);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_str("\143\157\156\163\164\137\163\164\162", 9u);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B121; }
BODY_B2: ;
    r[2] = v_bool(v_cmp(a0, v_i64(2LL)) == 0);
    if ((r[2]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[3] = v_str("\143\157\156\163\164\137\142\171\164\145\163", 11u);
    { ktr_val_t _t0 = r[3]; bp[0] = _t0; goto BODY_B121; }
BODY_B4: ;
    r[4] = v_bool(v_cmp(a0, v_i64(3LL)) == 0);
    if ((r[4]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[5] = v_str("\143\157\160\171", 4u);
    { ktr_val_t _t0 = r[5]; bp[0] = _t0; goto BODY_B121; }
BODY_B6: ;
    r[6] = v_bool(v_cmp(a0, v_i64(16LL)) == 0);
    if ((r[6]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    r[7] = v_str("\141\144\144", 3u);
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B121; }
BODY_B8: ;
    r[8] = v_bool(v_cmp(a0, v_i64(17LL)) == 0);
    if ((r[8]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    r[9] = v_str("\163\165\142", 3u);
    { ktr_val_t _t0 = r[9]; bp[0] = _t0; goto BODY_B121; }
BODY_B10: ;
    r[10] = v_bool(v_cmp(a0, v_i64(18LL)) == 0);
    if ((r[10]).i != 0)
    { goto BODY_B11; }
    else
    { goto BODY_B12; }
BODY_B11: ;
    r[11] = v_str("\155\165\154", 3u);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B121; }
BODY_B12: ;
    r[12] = v_bool(v_cmp(a0, v_i64(19LL)) == 0);
    if ((r[12]).i != 0)
    { goto BODY_B13; }
    else
    { goto BODY_B14; }
BODY_B13: ;
    r[13] = v_str("\144\151\166", 3u);
    { ktr_val_t _t0 = r[13]; bp[0] = _t0; goto BODY_B121; }
BODY_B14: ;
    r[14] = v_bool(v_cmp(a0, v_i64(20LL)) == 0);
    if ((r[14]).i != 0)
    { goto BODY_B15; }
    else
    { goto BODY_B16; }
BODY_B15: ;
    r[15] = v_str("\155\157\144", 3u);
    { ktr_val_t _t0 = r[15]; bp[0] = _t0; goto BODY_B121; }
BODY_B16: ;
    r[16] = v_bool(v_cmp(a0, v_i64(21LL)) == 0);
    if ((r[16]).i != 0)
    { goto BODY_B17; }
    else
    { goto BODY_B18; }
BODY_B17: ;
    r[17] = v_str("\156\145\147", 3u);
    { ktr_val_t _t0 = r[17]; bp[0] = _t0; goto BODY_B121; }
BODY_B18: ;
    r[18] = v_bool(v_cmp(a0, v_i64(22LL)) == 0);
    if ((r[18]).i != 0)
    { goto BODY_B19; }
    else
    { goto BODY_B20; }
BODY_B19: ;
    r[19] = v_str("\167\141\144\144", 4u);
    { ktr_val_t _t0 = r[19]; bp[0] = _t0; goto BODY_B121; }
BODY_B20: ;
    r[20] = v_bool(v_cmp(a0, v_i64(23LL)) == 0);
    if ((r[20]).i != 0)
    { goto BODY_B21; }
    else
    { goto BODY_B22; }
BODY_B21: ;
    r[21] = v_str("\167\163\165\142", 4u);
    { ktr_val_t _t0 = r[21]; bp[0] = _t0; goto BODY_B121; }
BODY_B22: ;
    r[22] = v_bool(v_cmp(a0, v_i64(24LL)) == 0);
    if ((r[22]).i != 0)
    { goto BODY_B23; }
    else
    { goto BODY_B24; }
BODY_B23: ;
    r[23] = v_str("\167\155\165\154", 4u);
    { ktr_val_t _t0 = r[23]; bp[0] = _t0; goto BODY_B121; }
BODY_B24: ;
    r[24] = v_bool(v_cmp(a0, v_i64(25LL)) == 0);
    if ((r[24]).i != 0)
    { goto BODY_B25; }
    else
    { goto BODY_B26; }
BODY_B25: ;
    r[25] = v_str("\141\156\144\137\142\151\164\163", 8u);
    { ktr_val_t _t0 = r[25]; bp[0] = _t0; goto BODY_B121; }
BODY_B26: ;
    r[26] = v_bool(v_cmp(a0, v_i64(26LL)) == 0);
    if ((r[26]).i != 0)
    { goto BODY_B27; }
    else
    { goto BODY_B28; }
BODY_B27: ;
    r[27] = v_str("\157\162\137\142\151\164\163", 7u);
    { ktr_val_t _t0 = r[27]; bp[0] = _t0; goto BODY_B121; }
BODY_B28: ;
    r[28] = v_bool(v_cmp(a0, v_i64(27LL)) == 0);
    if ((r[28]).i != 0)
    { goto BODY_B29; }
    else
    { goto BODY_B30; }
BODY_B29: ;
    r[29] = v_str("\170\157\162", 3u);
    { ktr_val_t _t0 = r[29]; bp[0] = _t0; goto BODY_B121; }
BODY_B30: ;
    r[30] = v_bool(v_cmp(a0, v_i64(28LL)) == 0);
    if ((r[30]).i != 0)
    { goto BODY_B31; }
    else
    { goto BODY_B32; }
BODY_B31: ;
    r[31] = v_str("\163\150\154", 3u);
    { ktr_val_t _t0 = r[31]; bp[0] = _t0; goto BODY_B121; }
BODY_B32: ;
    r[32] = v_bool(v_cmp(a0, v_i64(29LL)) == 0);
    if ((r[32]).i != 0)
    { goto BODY_B33; }
    else
    { goto BODY_B34; }
BODY_B33: ;
    r[33] = v_str("\163\150\162", 3u);
    { ktr_val_t _t0 = r[33]; bp[0] = _t0; goto BODY_B121; }
BODY_B34: ;
    r[34] = v_bool(v_cmp(a0, v_i64(30LL)) == 0);
    if ((r[34]).i != 0)
    { goto BODY_B35; }
    else
    { goto BODY_B36; }
BODY_B35: ;
    r[35] = v_str("\165\163\150\162", 4u);
    { ktr_val_t _t0 = r[35]; bp[0] = _t0; goto BODY_B121; }
BODY_B36: ;
    r[36] = v_bool(v_cmp(a0, v_i64(32LL)) == 0);
    if ((r[36]).i != 0)
    { goto BODY_B37; }
    else
    { goto BODY_B38; }
BODY_B37: ;
    r[37] = v_str("\145\161", 2u);
    { ktr_val_t _t0 = r[37]; bp[0] = _t0; goto BODY_B121; }
BODY_B38: ;
    r[38] = v_bool(v_cmp(a0, v_i64(33LL)) == 0);
    if ((r[38]).i != 0)
    { goto BODY_B39; }
    else
    { goto BODY_B40; }
BODY_B39: ;
    r[39] = v_str("\156\145", 2u);
    { ktr_val_t _t0 = r[39]; bp[0] = _t0; goto BODY_B121; }
BODY_B40: ;
    r[40] = v_bool(v_cmp(a0, v_i64(34LL)) == 0);
    if ((r[40]).i != 0)
    { goto BODY_B41; }
    else
    { goto BODY_B42; }
BODY_B41: ;
    r[41] = v_str("\154\164", 2u);
    { ktr_val_t _t0 = r[41]; bp[0] = _t0; goto BODY_B121; }
BODY_B42: ;
    r[42] = v_bool(v_cmp(a0, v_i64(35LL)) == 0);
    if ((r[42]).i != 0)
    { goto BODY_B43; }
    else
    { goto BODY_B44; }
BODY_B43: ;
    r[43] = v_str("\154\145", 2u);
    { ktr_val_t _t0 = r[43]; bp[0] = _t0; goto BODY_B121; }
BODY_B44: ;
    r[44] = v_bool(v_cmp(a0, v_i64(36LL)) == 0);
    if ((r[44]).i != 0)
    { goto BODY_B45; }
    else
    { goto BODY_B46; }
BODY_B45: ;
    r[45] = v_str("\147\164", 2u);
    { ktr_val_t _t0 = r[45]; bp[0] = _t0; goto BODY_B121; }
BODY_B46: ;
    r[46] = v_bool(v_cmp(a0, v_i64(37LL)) == 0);
    if ((r[46]).i != 0)
    { goto BODY_B47; }
    else
    { goto BODY_B48; }
BODY_B47: ;
    r[47] = v_str("\147\145", 2u);
    { ktr_val_t _t0 = r[47]; bp[0] = _t0; goto BODY_B121; }
BODY_B48: ;
    r[48] = v_bool(v_cmp(a0, v_i64(38LL)) == 0);
    if ((r[48]).i != 0)
    { goto BODY_B49; }
    else
    { goto BODY_B50; }
BODY_B49: ;
    r[49] = v_str("\156\157\164", 3u);
    { ktr_val_t _t0 = r[49]; bp[0] = _t0; goto BODY_B121; }
BODY_B50: ;
    r[50] = v_bool(v_cmp(a0, v_i64(39LL)) == 0);
    if ((r[50]).i != 0)
    { goto BODY_B51; }
    else
    { goto BODY_B52; }
BODY_B51: ;
    r[51] = v_str("\141\156\144", 3u);
    { ktr_val_t _t0 = r[51]; bp[0] = _t0; goto BODY_B121; }
BODY_B52: ;
    r[52] = v_bool(v_cmp(a0, v_i64(40LL)) == 0);
    if ((r[52]).i != 0)
    { goto BODY_B53; }
    else
    { goto BODY_B54; }
BODY_B53: ;
    r[53] = v_str("\157\162", 2u);
    { ktr_val_t _t0 = r[53]; bp[0] = _t0; goto BODY_B121; }
BODY_B54: ;
    r[54] = v_bool(v_cmp(a0, v_i64(41LL)) == 0);
    if ((r[54]).i != 0)
    { goto BODY_B55; }
    else
    { goto BODY_B56; }
BODY_B55: ;
    r[55] = v_str("\163\145\154", 3u);
    { ktr_val_t _t0 = r[55]; bp[0] = _t0; goto BODY_B121; }
BODY_B56: ;
    r[56] = v_bool(v_cmp(a0, v_i64(48LL)) == 0);
    if ((r[56]).i != 0)
    { goto BODY_B57; }
    else
    { goto BODY_B58; }
BODY_B57: ;
    r[57] = v_str("\164\165\160", 3u);
    { ktr_val_t _t0 = r[57]; bp[0] = _t0; goto BODY_B121; }
BODY_B58: ;
    r[58] = v_bool(v_cmp(a0, v_i64(49LL)) == 0);
    if ((r[58]).i != 0)
    { goto BODY_B59; }
    else
    { goto BODY_B60; }
BODY_B59: ;
    r[59] = v_str("\160\162\157\152", 4u);
    { ktr_val_t _t0 = r[59]; bp[0] = _t0; goto BODY_B121; }
BODY_B60: ;
    r[60] = v_bool(v_cmp(a0, v_i64(50LL)) == 0);
    if ((r[60]).i != 0)
    { goto BODY_B61; }
    else
    { goto BODY_B62; }
BODY_B61: ;
    r[61] = v_str("\151\156\152", 3u);
    { ktr_val_t _t0 = r[61]; bp[0] = _t0; goto BODY_B121; }
BODY_B62: ;
    r[62] = v_bool(v_cmp(a0, v_i64(64LL)) == 0);
    if ((r[62]).i != 0)
    { goto BODY_B63; }
    else
    { goto BODY_B64; }
BODY_B63: ;
    r[63] = v_str("\163\164\162\137\154\145\156", 7u);
    { ktr_val_t _t0 = r[63]; bp[0] = _t0; goto BODY_B121; }
BODY_B64: ;
    r[64] = v_bool(v_cmp(a0, v_i64(65LL)) == 0);
    if ((r[64]).i != 0)
    { goto BODY_B65; }
    else
    { goto BODY_B66; }
BODY_B65: ;
    r[65] = v_str("\142\171\164\145\163\137\154\145\156", 9u);
    { ktr_val_t _t0 = r[65]; bp[0] = _t0; goto BODY_B121; }
BODY_B66: ;
    r[66] = v_bool(v_cmp(a0, v_i64(66LL)) == 0);
    if ((r[66]).i != 0)
    { goto BODY_B67; }
    else
    { goto BODY_B68; }
BODY_B67: ;
    r[67] = v_str("\163\164\162\137\143\157\156\143\141\164", 10u);
    { ktr_val_t _t0 = r[67]; bp[0] = _t0; goto BODY_B121; }
BODY_B68: ;
    r[68] = v_bool(v_cmp(a0, v_i64(67LL)) == 0);
    if ((r[68]).i != 0)
    { goto BODY_B69; }
    else
    { goto BODY_B70; }
BODY_B69: ;
    r[69] = v_str("\142\171\164\145\163\137\143\157\156\143\141\164", 12u);
    { ktr_val_t _t0 = r[69]; bp[0] = _t0; goto BODY_B121; }
BODY_B70: ;
    r[70] = v_bool(v_cmp(a0, v_i64(68LL)) == 0);
    if ((r[70]).i != 0)
    { goto BODY_B71; }
    else
    { goto BODY_B72; }
BODY_B71: ;
    r[71] = v_str("\163\164\162\137\163\154\151\143\145", 9u);
    { ktr_val_t _t0 = r[71]; bp[0] = _t0; goto BODY_B121; }
BODY_B72: ;
    r[72] = v_bool(v_cmp(a0, v_i64(69LL)) == 0);
    if ((r[72]).i != 0)
    { goto BODY_B73; }
    else
    { goto BODY_B74; }
BODY_B73: ;
    r[73] = v_str("\142\171\164\145\163\137\163\154\151\143\145", 11u);
    { ktr_val_t _t0 = r[73]; bp[0] = _t0; goto BODY_B121; }
BODY_B74: ;
    r[74] = v_bool(v_cmp(a0, v_i64(70LL)) == 0);
    if ((r[74]).i != 0)
    { goto BODY_B75; }
    else
    { goto BODY_B76; }
BODY_B75: ;
    r[75] = v_str("\142\171\164\145\137\141\164", 7u);
    { ktr_val_t _t0 = r[75]; bp[0] = _t0; goto BODY_B121; }
BODY_B76: ;
    r[76] = v_bool(v_cmp(a0, v_i64(71LL)) == 0);
    if ((r[76]).i != 0)
    { goto BODY_B77; }
    else
    { goto BODY_B78; }
BODY_B77: ;
    r[77] = v_str("\163\164\162\137\164\157\137\142\171\164\145\163", 12u);
    { ktr_val_t _t0 = r[77]; bp[0] = _t0; goto BODY_B121; }
BODY_B78: ;
    r[78] = v_bool(v_cmp(a0, v_i64(72LL)) == 0);
    if ((r[78]).i != 0)
    { goto BODY_B79; }
    else
    { goto BODY_B80; }
BODY_B79: ;
    r[79] = v_str("\142\171\164\145\163\137\164\157\137\163\164\162", 12u);
    { ktr_val_t _t0 = r[79]; bp[0] = _t0; goto BODY_B121; }
BODY_B80: ;
    r[80] = v_bool(v_cmp(a0, v_i64(80LL)) == 0);
    if ((r[80]).i != 0)
    { goto BODY_B81; }
    else
    { goto BODY_B82; }
BODY_B81: ;
    r[81] = v_str("\154\151\163\164\137\156\145\167", 8u);
    { ktr_val_t _t0 = r[81]; bp[0] = _t0; goto BODY_B121; }
BODY_B82: ;
    r[82] = v_bool(v_cmp(a0, v_i64(81LL)) == 0);
    if ((r[82]).i != 0)
    { goto BODY_B83; }
    else
    { goto BODY_B84; }
BODY_B83: ;
    r[83] = v_str("\154\151\163\164\137\157\146", 7u);
    { ktr_val_t _t0 = r[83]; bp[0] = _t0; goto BODY_B121; }
BODY_B84: ;
    r[84] = v_bool(v_cmp(a0, v_i64(82LL)) == 0);
    if ((r[84]).i != 0)
    { goto BODY_B85; }
    else
    { goto BODY_B86; }
BODY_B85: ;
    r[85] = v_str("\154\151\163\164\137\154\145\156", 8u);
    { ktr_val_t _t0 = r[85]; bp[0] = _t0; goto BODY_B121; }
BODY_B86: ;
    r[86] = v_bool(v_cmp(a0, v_i64(83LL)) == 0);
    if ((r[86]).i != 0)
    { goto BODY_B87; }
    else
    { goto BODY_B88; }
BODY_B87: ;
    r[87] = v_str("\154\151\163\164\137\160\165\163\150", 9u);
    { ktr_val_t _t0 = r[87]; bp[0] = _t0; goto BODY_B121; }
BODY_B88: ;
    r[88] = v_bool(v_cmp(a0, v_i64(84LL)) == 0);
    if ((r[88]).i != 0)
    { goto BODY_B89; }
    else
    { goto BODY_B90; }
BODY_B89: ;
    r[89] = v_str("\154\151\163\164\137\147\145\164", 8u);
    { ktr_val_t _t0 = r[89]; bp[0] = _t0; goto BODY_B121; }
BODY_B90: ;
    r[90] = v_bool(v_cmp(a0, v_i64(85LL)) == 0);
    if ((r[90]).i != 0)
    { goto BODY_B91; }
    else
    { goto BODY_B92; }
BODY_B91: ;
    r[91] = v_str("\154\151\163\164\137\163\145\164", 8u);
    { ktr_val_t _t0 = r[91]; bp[0] = _t0; goto BODY_B121; }
BODY_B92: ;
    r[92] = v_bool(v_cmp(a0, v_i64(86LL)) == 0);
    if ((r[92]).i != 0)
    { goto BODY_B93; }
    else
    { goto BODY_B94; }
BODY_B93: ;
    r[93] = v_str("\155\141\160\137\156\145\167", 7u);
    { ktr_val_t _t0 = r[93]; bp[0] = _t0; goto BODY_B121; }
BODY_B94: ;
    r[94] = v_bool(v_cmp(a0, v_i64(87LL)) == 0);
    if ((r[94]).i != 0)
    { goto BODY_B95; }
    else
    { goto BODY_B96; }
BODY_B95: ;
    r[95] = v_str("\155\141\160\137\154\145\156", 7u);
    { ktr_val_t _t0 = r[95]; bp[0] = _t0; goto BODY_B121; }
BODY_B96: ;
    r[96] = v_bool(v_cmp(a0, v_i64(88LL)) == 0);
    if ((r[96]).i != 0)
    { goto BODY_B97; }
    else
    { goto BODY_B98; }
BODY_B97: ;
    r[97] = v_str("\155\141\160\137\147\145\164", 7u);
    { ktr_val_t _t0 = r[97]; bp[0] = _t0; goto BODY_B121; }
BODY_B98: ;
    r[98] = v_bool(v_cmp(a0, v_i64(89LL)) == 0);
    if ((r[98]).i != 0)
    { goto BODY_B99; }
    else
    { goto BODY_B100; }
BODY_B99: ;
    r[99] = v_str("\155\141\160\137\160\165\164", 7u);
    { ktr_val_t _t0 = r[99]; bp[0] = _t0; goto BODY_B121; }
BODY_B100: ;
    r[100] = v_bool(v_cmp(a0, v_i64(90LL)) == 0);
    if ((r[100]).i != 0)
    { goto BODY_B101; }
    else
    { goto BODY_B102; }
BODY_B101: ;
    r[101] = v_str("\155\141\160\137\144\145\154", 7u);
    { ktr_val_t _t0 = r[101]; bp[0] = _t0; goto BODY_B121; }
BODY_B102: ;
    r[102] = v_bool(v_cmp(a0, v_i64(91LL)) == 0);
    if ((r[102]).i != 0)
    { goto BODY_B103; }
    else
    { goto BODY_B104; }
BODY_B103: ;
    r[103] = v_str("\155\141\160\137\153\145\171\163", 8u);
    { ktr_val_t _t0 = r[103]; bp[0] = _t0; goto BODY_B121; }
BODY_B104: ;
    r[104] = v_bool(v_cmp(a0, v_i64(96LL)) == 0);
    if ((r[104]).i != 0)
    { goto BODY_B105; }
    else
    { goto BODY_B106; }
BODY_B105: ;
    r[105] = v_str("\143\141\154\154", 4u);
    { ktr_val_t _t0 = r[105]; bp[0] = _t0; goto BODY_B121; }
BODY_B106: ;
    r[106] = v_bool(v_cmp(a0, v_i64(112LL)) == 0);
    if ((r[106]).i != 0)
    { goto BODY_B107; }
    else
    { goto BODY_B108; }
BODY_B107: ;
    r[107] = v_str("\145\155\151\164", 4u);
    { ktr_val_t _t0 = r[107]; bp[0] = _t0; goto BODY_B121; }
BODY_B108: ;
    r[108] = v_bool(v_cmp(a0, v_i64(113LL)) == 0);
    if ((r[108]).i != 0)
    { goto BODY_B109; }
    else
    { goto BODY_B110; }
BODY_B109: ;
    r[109] = v_str("\143\154\157\143\153", 5u);
    { ktr_val_t _t0 = r[109]; bp[0] = _t0; goto BODY_B121; }
BODY_B110: ;
    r[110] = v_bool(v_cmp(a0, v_i64(114LL)) == 0);
    if ((r[110]).i != 0)
    { goto BODY_B111; }
    else
    { goto BODY_B112; }
BODY_B111: ;
    r[111] = v_str("\162\141\156\144", 4u);
    { ktr_val_t _t0 = r[111]; bp[0] = _t0; goto BODY_B121; }
BODY_B112: ;
    r[112] = v_bool(v_cmp(a0, v_i64(115LL)) == 0);
    if ((r[112]).i != 0)
    { goto BODY_B113; }
    else
    { goto BODY_B114; }
BODY_B113: ;
    r[113] = v_str("\146\163\137\162\145\141\144", 7u);
    { ktr_val_t _t0 = r[113]; bp[0] = _t0; goto BODY_B121; }
BODY_B114: ;
    r[114] = v_bool(v_cmp(a0, v_i64(116LL)) == 0);
    if ((r[114]).i != 0)
    { goto BODY_B115; }
    else
    { goto BODY_B116; }
BODY_B115: ;
    r[115] = v_str("\156\145\164", 3u);
    { ktr_val_t _t0 = r[115]; bp[0] = _t0; goto BODY_B121; }
BODY_B116: ;
    r[116] = v_bool(v_cmp(a0, v_i64(120LL)) == 0);
    if ((r[116]).i != 0)
    { goto BODY_B117; }
    else
    { goto BODY_B118; }
BODY_B117: ;
    r[117] = v_str("\141\163\163\145\162\164", 6u);
    { ktr_val_t _t0 = r[117]; bp[0] = _t0; goto BODY_B121; }
BODY_B118: ;
    r[118] = v_bool(v_cmp(a0, v_i64(127LL)) == 0);
    if ((r[118]).i != 0)
    { goto BODY_B119; }
    else
    { goto BODY_B120; }
BODY_B119: ;
    r[119] = v_str("\150\157\154\145", 4u);
    { ktr_val_t _t0 = r[119]; bp[0] = _t0; goto BODY_B121; }
BODY_B120: ;
    r[120] = v_str("\151\156\166\141\154\151\144", 7u);
    { ktr_val_t _t0 = r[120]; bp[0] = _t0; goto BODY_B121; }
BODY_B121: ;
    r[121] = bp[0];
    BODY_out = r[121]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n27(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[26] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i < (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = bf_n106(a0, a1);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    { ktr_val_t _t0 = v_i64(-1LL); bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[2] = bp[0];
    r[3] = v_bool((r[2]).i >= (v_i64(48LL)).i);
    r[4] = v_bool((r[2]).i <= (v_i64(57LL)).i);
    r[5] = v_bool(((r[3]).i != 0) && ((r[4]).i != 0));
    if ((r[5]).i != 0)
    { goto BODY_B4; }
    else
    { goto BODY_B5; }
BODY_B4: ;
    r[6] = op_wsub(r[2], v_i64(48LL));
    r[7] = bf_n35(v_i64(1844674407370955161LL), a3);
    r[8] = v_bool(v_cmp(a3, v_i64(1844674407370955161LL)) == 0);
    r[9] = v_bool((r[6]).i > (v_i64(5LL)).i);
    r[10] = v_bool(((r[8]).i != 0) && ((r[9]).i != 0));
    r[11] = v_bool(((r[7]).i != 0) || ((r[10]).i != 0));
    if ((r[11]).i != 0)
    { goto BODY_B6; }
    else
    { goto BODY_B7; }
BODY_B5: ;
    r[12] = v_bool(!(a4).i);
    if ((r[12]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B6: ;
    r[13] = v_str("\165\066\064\040\157\166\145\162\146\154\157\167", 12u);
    r[14] = v_inj(0u, r[13]);
    { ktr_val_t _t0 = r[14]; bp[0] = _t0; goto BODY_B8; }
BODY_B7: ;
    r[15] = op_wadd(a1, v_i64(1LL));
    r[16] = op_wmul(a3, v_i64(10LL));
    r[17] = op_wadd(r[16], r[6]);
    r[18] = bf_n27(a0, r[15], a2, r[17], v_bool(1), fdec, 1);
    { ktr_val_t _t0 = r[18]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[19] = bp[0];
    { ktr_val_t _t0 = r[19]; bp[0] = _t0; goto BODY_B12; }
BODY_B9: ;
    r[20] = v_str("\145\170\160\145\143\164\145\144\040\165\156\163\151\147\156\145\144\040\151\156\164\145\147\145\162", 25u);
    r[21] = v_inj(0u, r[20]);
    { ktr_val_t _t0 = r[21]; bp[0] = _t0; goto BODY_B11; }
BODY_B10: ;
    r[22] = v_tup((const ktr_val_t[]){a3, a1}, 2u);
    r[23] = v_inj(1u, r[22]);
    { ktr_val_t _t0 = r[23]; bp[0] = _t0; goto BODY_B11; }
BODY_B11: ;
    r[24] = bp[0];
    { ktr_val_t _t0 = r[24]; bp[0] = _t0; goto BODY_B12; }
BODY_B12: ;
    r[25] = bp[0];
    BODY_out = r[25]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n28(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[14] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i >= (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_inj(1u, v_unit());
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B7; }
BODY_B2: ;
    r[2] = op_lget(a0, a1);
    { ktr_val_t _sv = r[2]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[3] = bf_n123();
    { ktr_val_t _t0 = r[3]; bp[0] = _t0; goto BODY_B4; }
BODY_B4: ;
    r[4] = bp[0];
    r[5] = v_proj(r[4], 11u);
    r[6] = v_proj(r[4], 9u);
    r[7] = v_i64((int64_t)(r[5]).len);
    r[8] = bf_n66(a0, a2, r[6], r[5], v_i64(0LL), r[7], 0LL, 0);
    { ktr_val_t _sv = r[8]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B5: ;
    r[9] = v_inj(0u, bp[0]);
    BODY_out = r[9]; goto BODY_EXIT;
BODY_B6: ;
    r[10] = bp[0];
    r[11] = op_wadd(a1, v_i64(1LL));
    r[12] = bf_n28(a0, r[11], a2, fdec, 1);
    { ktr_val_t _t0 = r[12]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[13] = bp[0];
    BODY_out = r[13]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n29(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a3, a2);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[32] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i >= (a3).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_tup((const ktr_val_t[]){a4, a1, a5}, 3u);
    r[2] = v_inj(1u, r[1]);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B8; }
BODY_B2: ;
    r[3] = bf_n121(a0, a1);
    { ktr_val_t _sv = r[3]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[4] = v_inj(0u, bp[0]);
    BODY_out = r[4]; goto BODY_EXIT;
BODY_B4: ;
    r[5] = bp[0];
    r[6] = v_proj(r[5], 0u);
    r[7] = v_proj(r[5], 1u);
    r[8] = v_i64((int64_t)(r[6]).len);
    r[9] = op_wsub(r[7], r[8]);
    r[10] = bf_n2(r[9]);
    r[11] = v_str("\040\123", 2u);
    r[12] = bf_n2(a2);
    r[13] = v_str("\040\142\171\164\145\163\075", 7u);
    r[14] = bf_n2(r[8]);
    r[15] = v_str("\012", 1u);
    r[16] = op_scat(r[14], r[15]);
    r[17] = op_scat(r[13], r[16]);
    r[18] = op_scat(r[12], r[17]);
    r[19] = op_scat(r[11], r[18]);
    r[20] = op_scat(r[10], r[19]);
    r[21] = op_b2s(r[6]);
    { ktr_val_t _sv = r[21]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B5: ;
    r[22] = bp[0];
    r[23] = v_str("\151\156\166\141\154\151\144\040\125\124\106\070", 12u);
    r[24] = v_inj(0u, r[23]);
    { ktr_val_t _t0 = r[24]; bp[0] = _t0; goto BODY_B7; }
BODY_B6: ;
    r[25] = bp[0];
    r[26] = op_wadd(a2, v_i64(1LL));
    r[27] = op_lpush(a4, r[25]);
    r[28] = bf_n14(a5, r[20]);
    r[29] = bf_n29(a0, r[7], r[26], a3, r[27], r[28], fdec, 1);
    { ktr_val_t _t0 = r[29]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[30] = bp[0];
    { ktr_val_t _t0 = r[30]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[31] = bp[0];
    BODY_out = r[31]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n30(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[6] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n82(a0, v_i64(7LL));
    r[1] = bf_n82(a0, v_i64(18LL));
    r[2] = v_i64((a0).i & (v_i64(4294967295LL)).i);
    r[3] = op_ushr(r[2], v_i64(3LL));
    r[4] = v_i64((r[1]).i ^ (r[3]).i);
    r[5] = v_i64((r[0]).i ^ (r[4]).i);
    BODY_out = r[5]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n31(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[3] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bytes((const uint8_t*)(a0).ptr, (a0).len);
    r[1] = v_bytes((const uint8_t*)(a1).ptr, (a1).len);
    r[2] = bf_n99(r[0], r[1]);
    BODY_out = r[2]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n32(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[9] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((int64_t)(a0).len);
    r[1] = v_bool(v_cmp(r[0], v_i64(0LL)) == 0);
    if ((r[1]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[2] = v_str("\133\135", 2u);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[3] = v_str("\133", 1u);
    r[4] = bf_n112(a0, v_i64(0LL), r[0], 0LL, 0);
    r[5] = v_str("\135", 1u);
    r[6] = op_scat(r[4], r[5]);
    r[7] = op_scat(r[3], r[6]);
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[8] = bp[0];
    BODY_out = r[8]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n33(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[5] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((a0).i & (a1).i);
    r[1] = v_i64((a0).i & (a2).i);
    r[2] = v_i64((a1).i & (a2).i);
    r[3] = v_i64((r[1]).i ^ (r[2]).i);
    r[4] = v_i64((r[0]).i ^ (r[3]).i);
    BODY_out = r[4]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n34(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[11] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i >= (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = v_bool(0); bp[0] = _t0; goto BODY_B8; }
BODY_B2: ;
    r[1] = op_lget(a0, a1);
    { ktr_val_t _sv = r[1]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[2] = v_list(NULL, 0u);
    r[3] = v_tup((const ktr_val_t[]){v_i64(0LL), r[2]}, 2u);
    { ktr_val_t _t0 = r[3]; bp[0] = _t0; goto BODY_B4; }
BODY_B4: ;
    r[4] = bp[0];
    r[5] = v_proj(r[4], 0u);
    r[6] = v_bool(v_cmp(r[5], a3) == 0);
    if ((r[6]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    { ktr_val_t _t0 = v_bool(1); bp[0] = _t0; goto BODY_B7; }
BODY_B6: ;
    r[7] = op_wadd(a1, v_i64(1LL));
    r[8] = bf_n34(a0, r[7], a2, a3, fdec, 1);
    { ktr_val_t _t0 = r[8]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[9] = bp[0];
    { ktr_val_t _t0 = r[9]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[10] = bp[0];
    BODY_out = r[10]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n35(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[5] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a0).i < (v_i64(0LL)).i);
    r[1] = v_bool((a1).i < (v_i64(0LL)).i);
    r[2] = v_bool(v_cmp(r[0], r[1]) != 0);
    if ((r[2]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[3] = v_bool((a0).i < (a1).i);
    { ktr_val_t _t0 = r[3]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[4] = bp[0];
    BODY_out = r[4]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n36(ktr_val_t a0, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[2] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto DEC_B0; goto DEC_B1; goto DEC_B2; goto DEC_B3; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = v_bool((a0).i < (v_i64(0LL)).i);
    if ((r[0]).i != 0)
    { goto DEC_B1; }
    else
    { goto DEC_B2; }
DEC_B1: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto DEC_B3; }
DEC_B2: ;
    { ktr_val_t _t0 = a0; bp[0] = _t0; goto DEC_B3; }
DEC_B3: ;
    r[1] = bp[0];
    DEC_out = r[1]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[21] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a0).i < (v_i64(10LL)).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = bf_n39(a0);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B21; }
BODY_B2: ;
    r[2] = v_bool((v_i64(10LL)).i > (v_i64(0LL)).i);
    if ((r[2]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[3] = op_div(a0, v_i64(10LL));
    { ktr_val_t _t0 = r[3]; bp[0] = _t0; goto BODY_B11; }
BODY_B4: ;
    r[4] = v_bool((v_i64(10LL)).i < (v_i64(-1LL)).i);
    if ((r[4]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[5] = op_div(a0, v_i64(10LL));
    { ktr_val_t _t0 = r[5]; bp[0] = _t0; goto BODY_B11; }
BODY_B6: ;
    r[6] = v_bool(v_cmp(v_i64(10LL), v_i64(0LL)) == 0);
    if ((r[6]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B11; }
BODY_B8: ;
    r[7] = v_bool((a0).i > (v_i64(-9223372036854775807LL - 1LL)).i);
    if ((r[7]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    r[8] = op_sub(v_i64(0LL), a0);
    { ktr_val_t _t0 = r[8]; bp[0] = _t0; goto BODY_B11; }
BODY_B10: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B11; }
BODY_B11: ;
    r[9] = bp[0];
    r[10] = bf_n36(r[9], fdec, 1);
    r[11] = v_bool((v_i64(10LL)).i > (v_i64(0LL)).i);
    if ((r[11]).i != 0)
    { goto BODY_B12; }
    else
    { goto BODY_B13; }
BODY_B12: ;
    r[12] = op_mod(a0, v_i64(10LL));
    { ktr_val_t _t0 = r[12]; bp[0] = _t0; goto BODY_B20; }
BODY_B13: ;
    r[13] = v_bool((v_i64(10LL)).i < (v_i64(-1LL)).i);
    if ((r[13]).i != 0)
    { goto BODY_B14; }
    else
    { goto BODY_B15; }
BODY_B14: ;
    r[14] = op_mod(a0, v_i64(10LL));
    { ktr_val_t _t0 = r[14]; bp[0] = _t0; goto BODY_B20; }
BODY_B15: ;
    r[15] = v_bool(v_cmp(v_i64(10LL), v_i64(0LL)) == 0);
    if ((r[15]).i != 0)
    { goto BODY_B16; }
    else
    { goto BODY_B17; }
BODY_B16: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B20; }
BODY_B17: ;
    r[16] = v_bool((a0).i > (v_i64(-9223372036854775807LL - 1LL)).i);
    if ((r[16]).i != 0)
    { goto BODY_B18; }
    else
    { goto BODY_B19; }
BODY_B18: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B20; }
BODY_B19: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B20; }
BODY_B20: ;
    r[17] = bp[0];
    r[18] = bf_n39(r[17]);
    r[19] = op_scat(r[10], r[18]);
    { ktr_val_t _t0 = r[19]; bp[0] = _t0; goto BODY_B21; }
BODY_B21: ;
    r[20] = bp[0];
    BODY_out = r[20]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n37(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[7] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_proj(a0, 0u);
    r[1] = v_proj(a0, 1u);
    r[2] = v_i64((int64_t)(r[0]).len);
    r[3] = bf_n122(r[0], v_i64(0LL), r[2], 0LL, 0);
    r[4] = v_i64((int64_t)(r[1]).len);
    r[5] = bf_n19(r[1], v_i64(0LL), r[4], 0LL, 0);
    r[6] = op_scat(r[3], r[5]);
    BODY_out = r[6]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n38(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[4] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n124(a0, a1, a2, a3);
    r[1] = op_wadd(a3, v_i64(4LL));
    r[2] = bf_n124(a0, a1, a2, r[1]);
    r[3] = bf_n117(r[0], r[2]);
    BODY_out = r[3]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n39(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[20] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool(v_cmp(a0, v_i64(0LL)) == 0);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_str("\060", 1u);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B19; }
BODY_B2: ;
    r[2] = v_bool(v_cmp(a0, v_i64(1LL)) == 0);
    if ((r[2]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[3] = v_str("\061", 1u);
    { ktr_val_t _t0 = r[3]; bp[0] = _t0; goto BODY_B19; }
BODY_B4: ;
    r[4] = v_bool(v_cmp(a0, v_i64(2LL)) == 0);
    if ((r[4]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[5] = v_str("\062", 1u);
    { ktr_val_t _t0 = r[5]; bp[0] = _t0; goto BODY_B19; }
BODY_B6: ;
    r[6] = v_bool(v_cmp(a0, v_i64(3LL)) == 0);
    if ((r[6]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    r[7] = v_str("\063", 1u);
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B19; }
BODY_B8: ;
    r[8] = v_bool(v_cmp(a0, v_i64(4LL)) == 0);
    if ((r[8]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    r[9] = v_str("\064", 1u);
    { ktr_val_t _t0 = r[9]; bp[0] = _t0; goto BODY_B19; }
BODY_B10: ;
    r[10] = v_bool(v_cmp(a0, v_i64(5LL)) == 0);
    if ((r[10]).i != 0)
    { goto BODY_B11; }
    else
    { goto BODY_B12; }
BODY_B11: ;
    r[11] = v_str("\065", 1u);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B19; }
BODY_B12: ;
    r[12] = v_bool(v_cmp(a0, v_i64(6LL)) == 0);
    if ((r[12]).i != 0)
    { goto BODY_B13; }
    else
    { goto BODY_B14; }
BODY_B13: ;
    r[13] = v_str("\066", 1u);
    { ktr_val_t _t0 = r[13]; bp[0] = _t0; goto BODY_B19; }
BODY_B14: ;
    r[14] = v_bool(v_cmp(a0, v_i64(7LL)) == 0);
    if ((r[14]).i != 0)
    { goto BODY_B15; }
    else
    { goto BODY_B16; }
BODY_B15: ;
    r[15] = v_str("\067", 1u);
    { ktr_val_t _t0 = r[15]; bp[0] = _t0; goto BODY_B19; }
BODY_B16: ;
    r[16] = v_bool(v_cmp(a0, v_i64(8LL)) == 0);
    if ((r[16]).i != 0)
    { goto BODY_B17; }
    else
    { goto BODY_B18; }
BODY_B17: ;
    r[17] = v_str("\070", 1u);
    { ktr_val_t _t0 = r[17]; bp[0] = _t0; goto BODY_B19; }
BODY_B18: ;
    r[18] = v_str("\071", 1u);
    { ktr_val_t _t0 = r[18]; bp[0] = _t0; goto BODY_B19; }
BODY_B19: ;
    r[19] = bp[0];
    BODY_out = r[19]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n40(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[19] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i >= (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_str("", 0u);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B8; }
BODY_B2: ;
    r[2] = op_wadd(a1, v_i64(1LL));
    r[3] = v_bool(v_cmp(r[2], a2) == 0);
    if ((r[3]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[4] = op_lget(a0, a1);
    { ktr_val_t _sv = r[4]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B4: ;
    r[5] = op_wsub(a2, a1);
    r[6] = op_ushr(r[5], v_i64(1LL));
    r[7] = op_wadd(a1, r[6]);
    r[8] = bf_n40(a0, a1, r[7], fdec, 1);
    r[9] = v_str("\054\040", 2u);
    r[10] = bf_n40(a0, r[7], a2, fdec, 1);
    r[11] = op_scat(r[9], r[10]);
    r[12] = op_scat(r[8], r[11]);
    { ktr_val_t _t0 = r[12]; bp[0] = _t0; goto BODY_B7; }
BODY_B5: ;
    r[13] = v_list(NULL, 0u);
    r[14] = v_tup((const ktr_val_t[]){v_i64(0LL), r[13]}, 2u);
    { ktr_val_t _t0 = r[14]; bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[15] = bp[0];
    r[16] = bf_n41(r[15]);
    { ktr_val_t _t0 = r[16]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[17] = bp[0];
    { ktr_val_t _t0 = r[17]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[18] = bp[0];
    BODY_out = r[18]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n41(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[11] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_str("\105\144\147\145\040\173\040\164\157\072\040", 11u);
    r[1] = v_proj(a0, 0u);
    r[2] = bf_n2(r[1]);
    r[3] = v_str("\054\040\141\162\147\163\072\040", 8u);
    r[4] = v_proj(a0, 1u);
    r[5] = bf_n61(r[4]);
    r[6] = v_str("\040\175", 2u);
    r[7] = op_scat(r[5], r[6]);
    r[8] = op_scat(r[3], r[7]);
    r[9] = op_scat(r[2], r[8]);
    r[10] = op_scat(r[0], r[9]);
    BODY_out = r[10]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n42(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[172] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_B22; goto BODY_B23; goto BODY_B24; goto BODY_B25; goto BODY_B26; goto BODY_B27; goto BODY_B28; goto BODY_B29; goto BODY_B30; goto BODY_B31; goto BODY_B32; goto BODY_B33; goto BODY_B34; goto BODY_B35; goto BODY_B36; goto BODY_B37; goto BODY_B38; goto BODY_B39; goto BODY_B40; goto BODY_B41; goto BODY_B42; goto BODY_B43; goto BODY_B44; goto BODY_B45; goto BODY_B46; goto BODY_B47; goto BODY_B48; goto BODY_B49; goto BODY_B50; goto BODY_B51; goto BODY_B52; goto BODY_B53; goto BODY_B54; goto BODY_B55; goto BODY_B56; goto BODY_B57; goto BODY_B58; goto BODY_B59; goto BODY_B60; goto BODY_B61; goto BODY_B62; goto BODY_B63; goto BODY_B64; goto BODY_B65; goto BODY_B66; goto BODY_B67; goto BODY_B68; goto BODY_B69; goto BODY_B70; goto BODY_B71; goto BODY_B72; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((int64_t)(a0).len);
    r[1] = v_bool((r[0]).i > (v_i64(67108864LL)).i);
    if ((r[1]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[2] = v_str("\146\151\154\145\040\145\170\143\145\145\144\163\040\166\062\040\154\151\155\151\164", 21u);
    r[3] = v_inj(0u, r[2]);
    { ktr_val_t _t0 = r[3]; bp[0] = _t0; goto BODY_B72; }
BODY_B2: ;
    r[4] = bf_n137(a0, v_i64(0LL), v_i64(8LL));
    { ktr_val_t _sv = r[4]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[5] = v_inj(0u, bp[0]);
    BODY_out = r[5]; goto BODY_EXIT;
BODY_B4: ;
    r[6] = bp[0];
    r[7] = v_proj(r[6], 0u);
    r[8] = v_bytes((const uint8_t*)"\102\101\111\106\101\111\000\002", 8u);
    r[9] = v_bool(v_cmp(r[7], r[8]) != 0);
    if ((r[9]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[10] = v_str("\142\141\144\040\166\062\040\155\141\147\151\143", 12u);
    r[11] = v_inj(0u, r[10]);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B71; }
BODY_B6: ;
    r[12] = bf_n134(a0, v_i64(8LL));
    { ktr_val_t _sv = r[12]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B7; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B8; }
    default: ktr_fault(); } }
BODY_B7: ;
    r[13] = v_inj(0u, bp[0]);
    BODY_out = r[13]; goto BODY_EXIT;
BODY_B8: ;
    r[14] = bp[0];
    r[15] = v_proj(r[14], 0u);
    r[16] = v_bool((r[15]).i >= (v_i64(8LL)).i);
    if ((r[16]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    r[17] = v_str("\151\156\166\141\154\151\144\040\146\154\141\147\163\057\162\145\163\145\162\166\145\144", 22u);
    r[18] = v_inj(0u, r[17]);
    { ktr_val_t _t0 = r[18]; bp[0] = _t0; goto BODY_B70; }
BODY_B10: ;
    r[19] = bf_n134(a0, v_i64(12LL));
    { ktr_val_t _sv = r[19]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B11; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B12; }
    default: ktr_fault(); } }
BODY_B11: ;
    r[20] = v_inj(0u, bp[0]);
    BODY_out = r[20]; goto BODY_EXIT;
BODY_B12: ;
    r[21] = bp[0];
    r[22] = v_proj(r[21], 0u);
    r[23] = op_wadd(r[22], v_i64(48LL));
    r[24] = v_bool(v_cmp(r[23], r[0]) != 0);
    if ((r[24]).i != 0)
    { goto BODY_B13; }
    else
    { goto BODY_B14; }
BODY_B13: ;
    r[25] = v_str("\160\141\171\154\157\141\144\040\163\151\172\145", 12u);
    r[26] = v_inj(0u, r[25]);
    { ktr_val_t _t0 = r[26]; bp[0] = _t0; goto BODY_B69; }
BODY_B14: ;
    r[27] = bf_n56(a0, v_i64(16LL));
    { ktr_val_t _sv = r[27]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B15; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B16; }
    default: ktr_fault(); } }
BODY_B15: ;
    r[28] = v_inj(0u, bp[0]);
    BODY_out = r[28]; goto BODY_EXIT;
BODY_B16: ;
    r[29] = bp[0];
    r[30] = v_proj(r[29], 0u);
    r[31] = v_bool(v_cmp(a1, r[30]) != 0);
    if ((r[31]).i != 0)
    { goto BODY_B17; }
    else
    { goto BODY_B18; }
BODY_B17: ;
    r[32] = v_str("\160\141\171\154\157\141\144\040\143\150\145\143\153\163\165\155", 16u);
    r[33] = v_inj(0u, r[32]);
    { ktr_val_t _t0 = r[33]; bp[0] = _t0; goto BODY_B68; }
BODY_B18: ;
    r[34] = bf_n134(a0, v_i64(48LL));
    { ktr_val_t _sv = r[34]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B19; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B20; }
    default: ktr_fault(); } }
BODY_B19: ;
    r[35] = v_inj(0u, bp[0]);
    BODY_out = r[35]; goto BODY_EXIT;
BODY_B20: ;
    r[36] = bp[0];
    r[37] = v_proj(r[36], 0u);
    r[38] = v_bool(v_cmp(r[37], v_i64(2LL)) != 0);
    if ((r[38]).i != 0)
    { goto BODY_B21; }
    else
    { goto BODY_B22; }
BODY_B21: ;
    r[39] = v_str("\167\162\157\156\147\040\111\122", 8u);
    r[40] = v_inj(0u, r[39]);
    { ktr_val_t _t0 = r[40]; bp[0] = _t0; goto BODY_B67; }
BODY_B22: ;
    r[41] = bf_n121(a0, v_i64(52LL));
    { ktr_val_t _sv = r[41]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B23; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B24; }
    default: ktr_fault(); } }
BODY_B23: ;
    r[42] = v_inj(0u, bp[0]);
    BODY_out = r[42]; goto BODY_EXIT;
BODY_B24: ;
    r[43] = bp[0];
    r[44] = v_proj(r[43], 0u);
    r[45] = op_b2s(r[44]);
    { ktr_val_t _sv = r[45]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B25; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B26; }
    default: ktr_fault(); } }
BODY_B25: ;
    r[46] = bp[0];
    r[47] = v_str("", 0u);
    { ktr_val_t _t0 = r[47]; bp[0] = _t0; goto BODY_B27; }
BODY_B26: ;
    r[48] = bp[0];
    { ktr_val_t _t0 = r[48]; bp[0] = _t0; goto BODY_B27; }
BODY_B27: ;
    r[49] = bp[0];
    r[50] = v_proj(r[43], 0u);
    r[51] = op_b2s(r[50]);
    { ktr_val_t _sv = r[51]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B28; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B29; }
    default: ktr_fault(); } }
BODY_B28: ;
    r[52] = bp[0];
    { ktr_val_t _t0 = v_bool(0); bp[0] = _t0; goto BODY_B30; }
BODY_B29: ;
    r[53] = bp[0];
    { ktr_val_t _t0 = v_bool(1); bp[0] = _t0; goto BODY_B30; }
BODY_B30: ;
    r[54] = bp[0];
    r[55] = v_bool(!(r[54]).i);
    if ((r[55]).i != 0)
    { goto BODY_B31; }
    else
    { goto BODY_B32; }
BODY_B31: ;
    r[56] = v_str("\155\157\144\165\154\145\040\156\141\155\145", 11u);
    r[57] = v_inj(0u, r[56]);
    { ktr_val_t _t0 = r[57]; bp[0] = _t0; goto BODY_B66; }
BODY_B32: ;
    r[58] = v_str("\166\062\040", 3u);
    r[59] = bf_n25(r[49]);
    r[60] = v_str("\040\146\154\141\147\163\075", 7u);
    r[61] = bf_n2(r[15]);
    r[62] = v_str("\040\154\145\156\147\164\150\075", 8u);
    r[63] = bf_n2(r[22]);
    r[64] = v_str("\040\050\141\142\163\157\154\165\164\145\040\144\145\143\151\155\141\154\040\157\146\146\163\145\164\163\051\012", 28u);
    r[65] = op_scat(r[63], r[64]);
    r[66] = op_scat(r[62], r[65]);
    r[67] = op_scat(r[61], r[66]);
    r[68] = op_scat(r[60], r[67]);
    r[69] = op_scat(r[59], r[68]);
    r[70] = op_scat(r[58], r[69]);
    r[71] = bf_n118();
    r[72] = bf_n14(r[71], r[70]);
    r[73] = v_proj(r[43], 1u);
    r[74] = bf_n81(a0, r[73]);
    { ktr_val_t _sv = r[74]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B33; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B34; }
    default: ktr_fault(); } }
BODY_B33: ;
    r[75] = v_inj(0u, bp[0]);
    BODY_out = r[75]; goto BODY_EXIT;
BODY_B34: ;
    r[76] = bp[0];
    r[77] = v_proj(r[76], 1u);
    r[78] = v_proj(r[76], 0u);
    r[79] = v_list(NULL, 0u);
    r[80] = bf_n8(a0, r[77], v_i64(0LL), r[78], r[79], r[72], 0LL, 0);
    { ktr_val_t _sv = r[80]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B35; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B36; }
    default: ktr_fault(); } }
BODY_B35: ;
    r[81] = v_inj(0u, bp[0]);
    BODY_out = r[81]; goto BODY_EXIT;
BODY_B36: ;
    r[82] = bp[0];
    r[83] = v_proj(r[82], 0u);
    r[84] = v_proj(r[82], 1u);
    r[85] = bf_n81(a0, r[84]);
    { ktr_val_t _sv = r[85]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B37; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B38; }
    default: ktr_fault(); } }
BODY_B37: ;
    r[86] = v_inj(0u, bp[0]);
    BODY_out = r[86]; goto BODY_EXIT;
BODY_B38: ;
    r[87] = bp[0];
    r[88] = v_proj(r[87], 1u);
    r[89] = v_proj(r[87], 0u);
    r[90] = v_list(NULL, 0u);
    r[91] = v_proj(r[82], 2u);
    r[92] = bf_n29(a0, r[88], v_i64(0LL), r[89], r[90], r[91], 0LL, 0);
    { ktr_val_t _sv = r[92]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B39; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B40; }
    default: ktr_fault(); } }
BODY_B39: ;
    r[93] = v_inj(0u, bp[0]);
    BODY_out = r[93]; goto BODY_EXIT;
BODY_B40: ;
    r[94] = bp[0];
    r[95] = v_proj(r[94], 0u);
    r[96] = v_proj(r[94], 1u);
    r[97] = bf_n81(a0, r[96]);
    { ktr_val_t _sv = r[97]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B41; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B42; }
    default: ktr_fault(); } }
BODY_B41: ;
    r[98] = v_inj(0u, bp[0]);
    BODY_out = r[98]; goto BODY_EXIT;
BODY_B42: ;
    r[99] = bp[0];
    r[100] = v_proj(r[99], 1u);
    r[101] = v_proj(r[99], 0u);
    r[102] = v_list(NULL, 0u);
    r[103] = v_proj(r[94], 2u);
    r[104] = bf_n75(a0, r[100], v_i64(0LL), r[101], r[102], r[103], 0LL, 0);
    { ktr_val_t _sv = r[104]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B43; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B44; }
    default: ktr_fault(); } }
BODY_B43: ;
    r[105] = v_inj(0u, bp[0]);
    BODY_out = r[105]; goto BODY_EXIT;
BODY_B44: ;
    r[106] = bp[0];
    r[107] = v_proj(r[106], 0u);
    r[108] = v_proj(r[106], 1u);
    r[109] = bf_n81(a0, r[108]);
    { ktr_val_t _sv = r[109]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B45; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B46; }
    default: ktr_fault(); } }
BODY_B45: ;
    r[110] = v_inj(0u, bp[0]);
    BODY_out = r[110]; goto BODY_EXIT;
BODY_B46: ;
    r[111] = bp[0];
    r[112] = v_proj(r[111], 1u);
    r[113] = v_proj(r[111], 0u);
    r[114] = v_i64((int64_t)(r[95]).len);
    r[115] = v_i64((int64_t)(r[107]).len);
    r[116] = v_list(NULL, 0u);
    r[117] = v_map(NULL, 0u);
    r[118] = v_bytes((const uint8_t*)"", 0u);
    r[119] = v_proj(r[106], 2u);
    r[120] = bf_n107(a0, r[112], v_i64(0LL), r[113], r[83], r[114], r[115], r[116], r[117], r[118], v_bool(0), r[119], v_bool(0), 0LL, 0);
    { ktr_val_t _sv = r[120]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B47; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B48; }
    default: ktr_fault(); } }
BODY_B47: ;
    r[121] = v_inj(0u, bp[0]);
    BODY_out = r[121]; goto BODY_EXIT;
BODY_B48: ;
    r[122] = bp[0];
    r[123] = v_proj(r[122], 0u);
    r[124] = v_proj(r[122], 1u);
    r[125] = v_proj(r[122], 4u);
    r[126] = v_proj(r[122], 2u);
    r[127] = bf_n81(a0, r[126]);
    { ktr_val_t _sv = r[127]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B49; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B50; }
    default: ktr_fault(); } }
BODY_B49: ;
    r[128] = v_inj(0u, bp[0]);
    BODY_out = r[128]; goto BODY_EXIT;
BODY_B50: ;
    r[129] = bp[0];
    r[130] = v_proj(r[129], 1u);
    r[131] = v_proj(r[129], 0u);
    r[132] = v_list(NULL, 0u);
    r[133] = v_str("", 0u);
    r[134] = v_proj(r[122], 3u);
    r[135] = bf_n6(a0, r[130], v_i64(0LL), r[131], r[95], r[124], r[132], r[133], v_bool(0), r[134], 0LL, 0);
    { ktr_val_t _sv = r[135]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B51; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B52; }
    default: ktr_fault(); } }
BODY_B51: ;
    r[136] = v_inj(0u, bp[0]);
    BODY_out = r[136]; goto BODY_EXIT;
BODY_B52: ;
    r[137] = bp[0];
    r[138] = v_proj(r[137], 0u);
    r[139] = v_proj(r[137], 1u);
    r[140] = v_i64((r[15]).i & (v_i64(2LL)).i);
    r[141] = v_bool(v_cmp(r[140], v_i64(0LL)) != 0);
    if ((r[141]).i != 0)
    { goto BODY_B53; }
    else
    { goto BODY_B54; }
BODY_B53: ;
    r[142] = bf_n81(a0, r[139]);
    { ktr_val_t _sv = r[142]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B55; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B56; }
    default: ktr_fault(); } }
BODY_B54: ;
    { ktr_val_t _t0 = r[139]; bp[0] = _t0; goto BODY_B59; }
BODY_B55: ;
    r[143] = v_inj(0u, bp[0]);
    BODY_out = r[143]; goto BODY_EXIT;
BODY_B56: ;
    r[144] = bp[0];
    r[145] = v_proj(r[144], 1u);
    r[146] = v_proj(r[144], 0u);
    r[147] = bf_n12(a0, r[145], v_i64(0LL), r[146], r[124], 0LL, 0);
    { ktr_val_t _sv = r[147]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B57; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B58; }
    default: ktr_fault(); } }
BODY_B57: ;
    r[148] = v_inj(0u, bp[0]);
    BODY_out = r[148]; goto BODY_EXIT;
BODY_B58: ;
    r[149] = bp[0];
    { ktr_val_t _t0 = r[149]; bp[0] = _t0; goto BODY_B59; }
BODY_B59: ;
    r[150] = bp[0];
    r[151] = v_bool(v_cmp(r[150], r[0]) != 0);
    if ((r[151]).i != 0)
    { goto BODY_B60; }
    else
    { goto BODY_B61; }
BODY_B60: ;
    r[152] = v_str("\164\162\141\151\154\151\156\147\040\160\141\171\154\157\141\144", 16u);
    r[153] = v_inj(0u, r[152]);
    { ktr_val_t _t0 = r[153]; bp[0] = _t0; goto BODY_B65; }
BODY_B61: ;
    r[154] = v_i64((r[15]).i & (v_i64(1LL)).i);
    r[155] = v_bool(v_cmp(r[154], v_i64(0LL)) != 0);
    r[156] = v_bool(v_cmp(r[125], r[155]) != 0);
    if ((r[156]).i != 0)
    { goto BODY_B62; }
    else
    { goto BODY_B63; }
BODY_B62: ;
    r[157] = v_str("\151\156\143\157\156\163\151\163\164\145\156\164\040\160\141\162\164\151\141\154\040\146\154\141\147", 25u);
    r[158] = v_inj(0u, r[157]);
    { ktr_val_t _t0 = r[158]; bp[0] = _t0; goto BODY_B64; }
BODY_B63: ;
    r[159] = v_proj(r[137], 2u);
    r[160] = bf_n37(r[159]);
    r[161] = v_tup((const ktr_val_t[]){r[15], r[95], r[107], r[123], r[138], r[160]}, 6u);
    r[162] = v_inj(1u, r[161]);
    { ktr_val_t _t0 = r[162]; bp[0] = _t0; goto BODY_B64; }
BODY_B64: ;
    r[163] = bp[0];
    { ktr_val_t _t0 = r[163]; bp[0] = _t0; goto BODY_B65; }
BODY_B65: ;
    r[164] = bp[0];
    { ktr_val_t _t0 = r[164]; bp[0] = _t0; goto BODY_B66; }
BODY_B66: ;
    r[165] = bp[0];
    { ktr_val_t _t0 = r[165]; bp[0] = _t0; goto BODY_B67; }
BODY_B67: ;
    r[166] = bp[0];
    { ktr_val_t _t0 = r[166]; bp[0] = _t0; goto BODY_B68; }
BODY_B68: ;
    r[167] = bp[0];
    { ktr_val_t _t0 = r[167]; bp[0] = _t0; goto BODY_B69; }
BODY_B69: ;
    r[168] = bp[0];
    { ktr_val_t _t0 = r[168]; bp[0] = _t0; goto BODY_B70; }
BODY_B70: ;
    r[169] = bp[0];
    { ktr_val_t _t0 = r[169]; bp[0] = _t0; goto BODY_B71; }
BODY_B71: ;
    r[170] = bp[0];
    { ktr_val_t _t0 = r[170]; bp[0] = _t0; goto BODY_B72; }
BODY_B72: ;
    r[171] = bp[0];
    BODY_out = r[171]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n43(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[8] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool(v_cmp(a0, v_i64(0LL)) == 0);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_str("\144\145\143", 3u);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B7; }
BODY_B2: ;
    r[2] = v_bool(v_cmp(a0, v_i64(1LL)) == 0);
    if ((r[2]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[3] = v_str("\160\162\145", 3u);
    { ktr_val_t _t0 = r[3]; bp[0] = _t0; goto BODY_B7; }
BODY_B4: ;
    r[4] = v_bool(v_cmp(a0, v_i64(2LL)) == 0);
    if ((r[4]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[5] = v_str("\160\157\163\164", 4u);
    { ktr_val_t _t0 = r[5]; bp[0] = _t0; goto BODY_B7; }
BODY_B6: ;
    r[6] = v_str("\142\157\144\171", 4u);
    { ktr_val_t _t0 = r[6]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[7] = bp[0];
    BODY_out = r[7]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n44(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[5] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n82(a0, v_i64(2LL));
    r[1] = bf_n82(a0, v_i64(13LL));
    r[2] = bf_n82(a0, v_i64(22LL));
    r[3] = v_i64((r[1]).i ^ (r[2]).i);
    r[4] = v_i64((r[0]).i ^ (r[3]).i);
    BODY_out = r[4]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n45(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, v_i64(0LL));
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[12] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i <= (v_i64(0LL)).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_tup((const ktr_val_t[]){a3, a1}, 2u);
    r[2] = v_inj(1u, r[1]);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B5; }
BODY_B2: ;
    r[3] = bf_n85(a0, a1);
    { ktr_val_t _sv = r[3]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[4] = v_inj(0u, bp[0]);
    BODY_out = r[4]; goto BODY_EXIT;
BODY_B4: ;
    r[5] = bp[0];
    r[6] = v_proj(r[5], 1u);
    r[7] = op_wsub(a2, v_i64(1LL));
    r[8] = v_proj(r[5], 0u);
    r[9] = op_lpush(a3, r[8]);
    r[10] = bf_n45(a0, r[6], r[7], r[9], fdec, 1);
    { ktr_val_t _t0 = r[10]; bp[0] = _t0; goto BODY_B5; }
BODY_B5: ;
    r[11] = bp[0];
    BODY_out = r[11]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n46(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[4] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((a0).i & (a1).i);
    r[1] = v_i64((a0).i ^ (v_i64(4294967295LL)).i);
    r[2] = v_i64((r[1]).i & (a2).i);
    r[3] = v_i64((r[0]).i ^ (r[2]).i);
    BODY_out = r[3]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n47(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a3, a2);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[10] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i >= (a3).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B9; }
BODY_B2: ;
    r[1] = bf_n106(a0, a2);
    r[2] = bf_n106(a1, a2);
    r[3] = v_bool((r[1]).i < (r[2]).i);
    if ((r[3]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    { ktr_val_t _t0 = v_i64(-1LL); bp[0] = _t0; goto BODY_B8; }
BODY_B4: ;
    r[4] = v_bool((r[1]).i > (r[2]).i);
    if ((r[4]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B7; }
BODY_B6: ;
    r[5] = op_wadd(a2, v_i64(1LL));
    r[6] = bf_n47(a0, a1, r[5], a3, fdec, 1);
    { ktr_val_t _t0 = r[6]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[7] = bp[0];
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[8] = bp[0];
    { ktr_val_t _t0 = r[8]; bp[0] = _t0; goto BODY_B9; }
BODY_B9: ;
    r[9] = bp[0];
    BODY_out = r[9]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n48(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[2] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = op_wadd(a0, a1);
    r[1] = v_i64((r[0]).i & (v_i64(4294967295LL)).i);
    BODY_out = r[1]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n49(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[10] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((int64_t)(a0).len);
    r[1] = v_bool(v_cmp(r[0], v_i64(0LL)) == 0);
    if ((r[1]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[2] = v_str("\133\135", 2u);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[3] = v_str("\133", 1u);
    r[4] = bf_n135(a0, v_i64(0LL), r[0], 0LL, 0);
    r[5] = v_str("\135", 1u);
    r[6] = op_scat(r[4], r[5]);
    r[7] = op_scat(r[3], r[6]);
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[8] = bp[0];
    r[9] = v_bytes((const uint8_t*)(r[8]).ptr, (r[8]).len);
    BODY_out = r[9]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n50(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7, ktr_val_t a8, ktr_val_t a9) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    (void)a8;
    (void)a9;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[121] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_str("\042\145\170\145\143\165\164\151\157\156\040\157\156\154\171\073\040\156\157\040\147\145\156\145\162\141\154\040\143\157\155\160\151\154\145\162\040\157\162\040\163\141\146\145\164\171\040\160\162\157\157\146\042", 53u);
    r[1] = bf_n98(a6);
    r[2] = bf_n98(a0);
    r[3] = bf_n98(a1);
    r[4] = bf_n10(a3);
    r[5] = bf_n10(a4);
    r[6] = bf_n10(a2);
    r[7] = bf_n10(a5);
    if ((a7).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[8] = bf_n10(a8);
    { ktr_val_t _t0 = r[8]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[9] = v_str("\156\165\154\154", 4u);
    { ktr_val_t _t0 = r[9]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[10] = bp[0];
    if ((a7).i != 0)
    { goto BODY_B4; }
    else
    { goto BODY_B5; }
BODY_B4: ;
    r[11] = bf_n98(a9);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B6; }
BODY_B5: ;
    r[12] = v_str("\156\165\154\154", 4u);
    { ktr_val_t _t0 = r[12]; bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[13] = bp[0];
    r[14] = bf_n118();
    r[15] = v_str("\173\012\040\040\042\143\154\141\151\155\042\072\040", 13u);
    r[16] = v_str("\054\012", 2u);
    r[17] = op_scat(r[0], r[16]);
    r[18] = op_scat(r[15], r[17]);
    r[19] = bf_n14(r[14], r[18]);
    r[20] = v_str("\040\040\042\143\157\156\146\151\147\137\163\150\141\062\065\066\042\072\040", 19u);
    r[21] = v_str("\054\012", 2u);
    r[22] = op_scat(r[1], r[21]);
    r[23] = op_scat(r[20], r[22]);
    r[24] = bf_n14(r[19], r[23]);
    r[25] = v_str("\040\040\042\143\157\156\164\162\141\143\164\137\163\164\145\160\163\042\072\040", 20u);
    r[26] = v_str("\054\012", 2u);
    r[27] = op_scat(r[4], r[26]);
    r[28] = op_scat(r[25], r[27]);
    r[29] = bf_n14(r[24], r[28]);
    r[30] = v_str("\040\040\042\157\165\164\160\165\164\137\142\171\164\145\163\042\072\040", 18u);
    r[31] = v_str("\054\012", 2u);
    r[32] = op_scat(r[10], r[31]);
    r[33] = op_scat(r[30], r[32]);
    r[34] = bf_n14(r[29], r[33]);
    r[35] = v_str("\040\040\042\157\165\164\160\165\164\137\163\150\141\062\065\066\042\072\040", 19u);
    r[36] = v_str("\054\012", 2u);
    r[37] = op_scat(r[13], r[36]);
    r[38] = op_scat(r[35], r[37]);
    r[39] = bf_n14(r[34], r[38]);
    r[40] = v_str("\040\040\042\162\157\167\163\042\072\040", 10u);
    r[41] = v_str("\054\012", 2u);
    r[42] = op_scat(r[5], r[41]);
    r[43] = op_scat(r[40], r[42]);
    r[44] = bf_n14(r[39], r[43]);
    r[45] = v_str("\040\040\042\163\164\141\164\165\163\042\072\040", 12u);
    r[46] = v_str("\054\012", 2u);
    r[47] = op_scat(r[2], r[46]);
    r[48] = op_scat(r[45], r[47]);
    r[49] = bf_n14(r[44], r[48]);
    r[50] = v_str("\040\040\042\163\164\145\160\163\042\072\040", 11u);
    r[51] = v_str("\054\012", 2u);
    r[52] = op_scat(r[6], r[51]);
    r[53] = op_scat(r[50], r[52]);
    r[54] = bf_n14(r[49], r[53]);
    r[55] = v_str("\040\040\042\166\141\154\165\145\042\072\040", 11u);
    r[56] = v_str("\054\012", 2u);
    r[57] = op_scat(r[3], r[56]);
    r[58] = op_scat(r[55], r[57]);
    r[59] = bf_n14(r[54], r[58]);
    r[60] = v_str("\040\040\042\166\157\154\165\155\145\163\042\072\040", 13u);
    r[61] = v_str("\012", 1u);
    r[62] = op_scat(r[7], r[61]);
    r[63] = op_scat(r[60], r[62]);
    r[64] = bf_n14(r[59], r[63]);
    r[65] = v_str("\175", 1u);
    r[66] = bf_n14(r[64], r[65]);
    r[67] = bf_n37(r[66]);
    r[68] = bf_n118();
    r[69] = v_str("\173\042\143\154\141\151\155\042\072", 9u);
    r[70] = v_str("\054", 1u);
    r[71] = op_scat(r[0], r[70]);
    r[72] = op_scat(r[69], r[71]);
    r[73] = bf_n14(r[68], r[72]);
    r[74] = v_str("\042\143\157\156\146\151\147\137\163\150\141\062\065\066\042\072", 16u);
    r[75] = v_str("\054", 1u);
    r[76] = op_scat(r[1], r[75]);
    r[77] = op_scat(r[74], r[76]);
    r[78] = bf_n14(r[73], r[77]);
    r[79] = v_str("\042\143\157\156\164\162\141\143\164\137\163\164\145\160\163\042\072", 17u);
    r[80] = v_str("\054", 1u);
    r[81] = op_scat(r[4], r[80]);
    r[82] = op_scat(r[79], r[81]);
    r[83] = bf_n14(r[78], r[82]);
    r[84] = v_str("\042\157\165\164\160\165\164\137\142\171\164\145\163\042\072", 15u);
    r[85] = v_str("\054", 1u);
    r[86] = op_scat(r[10], r[85]);
    r[87] = op_scat(r[84], r[86]);
    r[88] = bf_n14(r[83], r[87]);
    r[89] = v_str("\042\157\165\164\160\165\164\137\163\150\141\062\065\066\042\072", 16u);
    r[90] = v_str("\054", 1u);
    r[91] = op_scat(r[13], r[90]);
    r[92] = op_scat(r[89], r[91]);
    r[93] = bf_n14(r[88], r[92]);
    r[94] = v_str("\042\162\157\167\163\042\072", 7u);
    r[95] = v_str("\054", 1u);
    r[96] = op_scat(r[5], r[95]);
    r[97] = op_scat(r[94], r[96]);
    r[98] = bf_n14(r[93], r[97]);
    r[99] = v_str("\042\163\164\141\164\165\163\042\072", 9u);
    r[100] = v_str("\054", 1u);
    r[101] = op_scat(r[2], r[100]);
    r[102] = op_scat(r[99], r[101]);
    r[103] = bf_n14(r[98], r[102]);
    r[104] = v_str("\042\163\164\145\160\163\042\072", 8u);
    r[105] = v_str("\054", 1u);
    r[106] = op_scat(r[6], r[105]);
    r[107] = op_scat(r[104], r[106]);
    r[108] = bf_n14(r[103], r[107]);
    r[109] = v_str("\042\166\141\154\165\145\042\072", 8u);
    r[110] = v_str("\054", 1u);
    r[111] = op_scat(r[3], r[110]);
    r[112] = op_scat(r[109], r[111]);
    r[113] = bf_n14(r[108], r[112]);
    r[114] = v_str("\042\166\157\154\165\155\145\163\042\072", 10u);
    r[115] = op_scat(r[114], r[7]);
    r[116] = bf_n14(r[113], r[115]);
    r[117] = v_str("\175", 1u);
    r[118] = bf_n14(r[116], r[117]);
    r[119] = bf_n37(r[118]);
    r[120] = v_tup((const ktr_val_t[]){r[67], r[119]}, 2u);
    BODY_out = r[120]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n51(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[13] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i >= (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = v_bool(1); bp[0] = _t0; goto BODY_B6; }
BODY_B2: ;
    r[1] = bf_n106(a0, a1);
    r[2] = v_bool((r[1]).i >= (v_i64(32LL)).i);
    r[3] = v_bool((r[1]).i <= (v_i64(126LL)).i);
    r[4] = v_bool(((r[2]).i != 0) && ((r[3]).i != 0));
    r[5] = v_bool(v_cmp(r[1], v_i64(34LL)) != 0);
    r[6] = v_bool(((r[4]).i != 0) && ((r[5]).i != 0));
    r[7] = v_bool(v_cmp(r[1], v_i64(92LL)) != 0);
    r[8] = v_bool(((r[6]).i != 0) && ((r[7]).i != 0));
    if ((r[8]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[9] = op_wadd(a1, v_i64(1LL));
    r[10] = bf_n51(a0, r[9], a2, fdec, 1);
    { ktr_val_t _t0 = r[10]; bp[0] = _t0; goto BODY_B5; }
BODY_B4: ;
    { ktr_val_t _t0 = v_bool(0); bp[0] = _t0; goto BODY_B5; }
BODY_B5: ;
    r[11] = bp[0];
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[12] = bp[0];
    BODY_out = r[12]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n52(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7, ktr_val_t a8, ktr_val_t a9, ktr_val_t a10, ktr_val_t a11, ktr_val_t a12, ktr_val_t a13, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    (void)a8;
    (void)a9;
    (void)a10;
    (void)a11;
    (void)a12;
    (void)a13;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a3, a2);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[128] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_B22; goto BODY_B23; goto BODY_B24; goto BODY_B25; goto BODY_B26; goto BODY_B27; goto BODY_B28; goto BODY_B29; goto BODY_B30; goto BODY_B31; goto BODY_B32; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i >= (a3).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_tup((const ktr_val_t[]){a8, a9, a10, a1, a11, a12, a13}, 7u);
    r[2] = v_inj(1u, r[1]);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B32; }
BODY_B2: ;
    r[3] = bf_n81(a0, a1);
    { ktr_val_t _sv = r[3]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[4] = v_inj(0u, bp[0]);
    BODY_out = r[4]; goto BODY_EXIT;
BODY_B4: ;
    r[5] = bp[0];
    r[6] = v_proj(r[5], 0u);
    r[7] = v_proj(r[5], 1u);
    r[8] = bf_n140(a0, r[7], r[6], a5, 0LL, 0);
    { ktr_val_t _sv = r[8]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B5: ;
    r[9] = v_inj(0u, bp[0]);
    BODY_out = r[9]; goto BODY_EXIT;
BODY_B6: ;
    r[10] = bp[0];
    r[11] = bf_n21(a0, r[10]);
    { ktr_val_t _sv = r[11]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B7; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B8; }
    default: ktr_fault(); } }
BODY_B7: ;
    r[12] = v_inj(0u, bp[0]);
    BODY_out = r[12]; goto BODY_EXIT;
BODY_B8: ;
    r[13] = bp[0];
    r[14] = v_proj(r[13], 0u);
    r[15] = v_proj(r[13], 1u);
    r[16] = v_bool((r[14]).i >= (v_i64(8LL)).i);
    if ((r[16]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    r[17] = v_str("\142\141\144\040\142\154\157\143\153\040\146\154\141\147\163", 15u);
    r[18] = v_inj(0u, r[17]);
    { ktr_val_t _t0 = r[18]; bp[0] = _t0; goto BODY_B31; }
BODY_B10: ;
    r[19] = v_i64((r[14]).i & (v_i64(2LL)).i);
    r[20] = v_bool(v_cmp(r[19], v_i64(0LL)) != 0);
    if ((r[20]).i != 0)
    { goto BODY_B11; }
    else
    { goto BODY_B12; }
BODY_B11: ;
    r[21] = bf_n85(a0, r[15]);
    { ktr_val_t _sv = r[21]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B13; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B14; }
    default: ktr_fault(); } }
BODY_B12: ;
    r[22] = v_tup((const ktr_val_t[]){v_i64(0LL), v_i64(0LL)}, 2u);
    r[23] = v_tup((const ktr_val_t[]){r[22], r[15]}, 2u);
    { ktr_val_t _t0 = r[23]; bp[0] = _t0; goto BODY_B15; }
BODY_B13: ;
    r[24] = v_inj(0u, bp[0]);
    BODY_out = r[24]; goto BODY_EXIT;
BODY_B14: ;
    r[25] = bp[0];
    { ktr_val_t _t0 = r[25]; bp[0] = _t0; goto BODY_B15; }
BODY_B15: ;
    r[26] = bp[0];
    r[27] = v_proj(r[26], 0u);
    r[28] = v_proj(r[26], 1u);
    r[29] = v_i64((r[14]).i & (v_i64(4LL)).i);
    r[30] = v_bool(v_cmp(r[29], v_i64(0LL)) != 0);
    if ((r[30]).i != 0)
    { goto BODY_B16; }
    else
    { goto BODY_B17; }
BODY_B16: ;
    r[31] = bf_n85(a0, r[28]);
    { ktr_val_t _sv = r[31]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B18; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B19; }
    default: ktr_fault(); } }
BODY_B17: ;
    r[32] = v_tup((const ktr_val_t[]){v_i64(0LL), v_i64(0LL)}, 2u);
    r[33] = v_tup((const ktr_val_t[]){r[32], r[28]}, 2u);
    { ktr_val_t _t0 = r[33]; bp[0] = _t0; goto BODY_B20; }
BODY_B18: ;
    r[34] = v_inj(0u, bp[0]);
    BODY_out = r[34]; goto BODY_EXIT;
BODY_B19: ;
    r[35] = bp[0];
    { ktr_val_t _t0 = r[35]; bp[0] = _t0; goto BODY_B20; }
BODY_B20: ;
    r[36] = bp[0];
    r[37] = v_proj(r[36], 0u);
    r[38] = v_proj(r[36], 1u);
    r[39] = v_str("\040", 1u);
    r[40] = bf_n2(a1);
    r[41] = v_str("\040", 1u);
    r[42] = v_str("\040\102", 2u);
    r[43] = bf_n2(a2);
    r[44] = v_str("\040\163\154\157\164\163\075", 7u);
    r[45] = bf_n2(r[6]);
    r[46] = v_str("\040\146\154\141\147\163\075", 7u);
    r[47] = bf_n2(r[14]);
    r[48] = v_str("\040\151\156\166\075", 5u);
    r[49] = bf_n100(r[20], r[27]);
    r[50] = v_str("\040\144\145\143\075", 5u);
    r[51] = bf_n100(r[30], r[37]);
    r[52] = v_str("\012", 1u);
    r[53] = op_scat(r[51], r[52]);
    r[54] = op_scat(r[50], r[53]);
    r[55] = op_scat(r[49], r[54]);
    r[56] = op_scat(r[48], r[55]);
    r[57] = op_scat(r[47], r[56]);
    r[58] = op_scat(r[46], r[57]);
    r[59] = op_scat(r[45], r[58]);
    r[60] = op_scat(r[44], r[59]);
    r[61] = op_scat(r[43], r[60]);
    r[62] = op_scat(r[42], r[61]);
    r[63] = op_scat(a4, r[62]);
    r[64] = op_scat(r[41], r[63]);
    r[65] = op_scat(r[40], r[64]);
    r[66] = op_scat(r[39], r[65]);
    r[67] = bf_n14(a11, r[66]);
    r[68] = bf_n81(a0, r[38]);
    { ktr_val_t _sv = r[68]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B21; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B22; }
    default: ktr_fault(); } }
BODY_B21: ;
    r[69] = v_inj(0u, bp[0]);
    BODY_out = r[69]; goto BODY_EXIT;
BODY_B22: ;
    r[70] = bp[0];
    r[71] = v_proj(r[70], 1u);
    r[72] = v_proj(r[70], 0u);
    r[73] = v_list(NULL, 0u);
    r[74] = bf_n22(a0, r[71], r[72], a5, a6, a7, r[73], a9, a10, r[67], a12, 0LL, 0);
    { ktr_val_t _sv = r[74]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B23; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B24; }
    default: ktr_fault(); } }
BODY_B23: ;
    r[75] = v_inj(0u, bp[0]);
    BODY_out = r[75]; goto BODY_EXIT;
BODY_B24: ;
    r[76] = bp[0];
    r[77] = v_proj(r[76], 0u);
    r[78] = v_proj(r[76], 1u);
    r[79] = v_proj(r[76], 2u);
    r[80] = v_proj(r[76], 3u);
    r[81] = v_proj(r[76], 4u);
    r[82] = v_proj(r[76], 5u);
    r[83] = bf_n21(a0, r[80]);
    { ktr_val_t _sv = r[83]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B25; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B26; }
    default: ktr_fault(); } }
BODY_B25: ;
    r[84] = v_inj(0u, bp[0]);
    BODY_out = r[84]; goto BODY_EXIT;
BODY_B26: ;
    r[85] = bp[0];
    r[86] = v_proj(r[85], 0u);
    r[87] = v_proj(r[85], 1u);
    r[88] = bf_n105(a0, r[87], r[86], a6);
    { ktr_val_t _sv = r[88]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B27; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B28; }
    default: ktr_fault(); } }
BODY_B27: ;
    r[89] = v_inj(0u, bp[0]);
    BODY_out = r[89]; goto BODY_EXIT;
BODY_B28: ;
    r[90] = bp[0];
    r[91] = v_proj(r[90], 0u);
    r[92] = v_proj(r[90], 1u);
    r[93] = v_proj(r[90], 2u);
    r[94] = v_list(NULL, 0u);
    r[95] = bf_n58(a0, r[93], r[92], r[94], 0LL, 0);
    { ktr_val_t _sv = r[95]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B29; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B30; }
    default: ktr_fault(); } }
BODY_B29: ;
    r[96] = v_inj(0u, bp[0]);
    BODY_out = r[96]; goto BODY_EXIT;
BODY_B30: ;
    r[97] = bp[0];
    r[98] = v_proj(r[97], 0u);
    r[99] = v_proj(r[97], 1u);
    r[100] = v_str("\040\040", 2u);
    r[101] = bf_n2(r[80]);
    r[102] = v_str("\040", 1u);
    r[103] = bf_n88(r[86]);
    r[104] = v_str("\040", 1u);
    r[105] = bf_n143(r[91]);
    r[106] = v_str("\040", 1u);
    r[107] = bf_n125(r[98]);
    r[108] = v_str("\012", 1u);
    r[109] = op_scat(r[107], r[108]);
    r[110] = op_scat(r[106], r[109]);
    r[111] = op_scat(r[105], r[110]);
    r[112] = op_scat(r[104], r[111]);
    r[113] = op_scat(r[103], r[112]);
    r[114] = op_scat(r[102], r[113]);
    r[115] = op_scat(r[101], r[114]);
    r[116] = op_scat(r[100], r[115]);
    r[117] = bf_n14(r[81], r[116]);
    r[118] = v_i64((r[14]).i & (v_i64(1LL)).i);
    r[119] = v_bool(v_cmp(r[118], v_i64(0LL)) != 0);
    r[120] = v_list(NULL, 0u);
    r[121] = v_tup((const ktr_val_t[]){a1, r[6], r[119], r[20], r[27], r[30], r[37], r[77], r[80], r[86], r[91], r[98], r[120]}, 13u);
    r[122] = op_wadd(a2, v_i64(1LL));
    r[123] = op_lpush(a8, r[121]);
    r[124] = op_wadd(a13, r[92]);
    r[125] = bf_n52(a0, r[99], r[122], a3, a4, a5, a6, a7, r[123], r[78], r[79], r[117], r[82], r[124], fdec, 1);
    { ktr_val_t _t0 = r[125]; bp[0] = _t0; goto BODY_B31; }
BODY_B31: ;
    r[126] = bp[0];
    { ktr_val_t _t0 = r[126]; bp[0] = _t0; goto BODY_B32; }
BODY_B32: ;
    r[127] = bp[0];
    BODY_out = r[127]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n53(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, v_i64(0LL));
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[13] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i <= (v_i64(0LL)).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_inj(1u, a1);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B7; }
BODY_B2: ;
    r[2] = bf_n81(a0, a1);
    { ktr_val_t _sv = r[2]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[3] = v_inj(0u, bp[0]);
    BODY_out = r[3]; goto BODY_EXIT;
BODY_B4: ;
    r[4] = bp[0];
    r[5] = v_proj(r[4], 1u);
    r[6] = v_proj(r[4], 0u);
    r[7] = bf_n59(a0, r[5], r[6], a3, a4, 0LL, 0);
    { ktr_val_t _sv = r[7]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B5: ;
    r[8] = v_inj(0u, bp[0]);
    BODY_out = r[8]; goto BODY_EXIT;
BODY_B6: ;
    r[9] = bp[0];
    r[10] = op_wsub(a2, v_i64(1LL));
    r[11] = bf_n53(a0, r[9], r[10], a3, a4, fdec, 1);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[12] = bp[0];
    BODY_out = r[12]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n54(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[15] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n2(a0);
    r[1] = v_str("\040\142\171\164\145\163\054\040", 8u);
    r[2] = bf_n2(a1);
    r[3] = v_str("\040\156\157\144\145\163\054\040", 8u);
    r[4] = bf_n2(a2);
    r[5] = v_str("\040\141\154\151\141\163\145\163\054\040\123\110\101\062\065\066\040", 17u);
    r[6] = v_str("\012", 1u);
    r[7] = op_scat(r[6], a4);
    r[8] = op_scat(a3, r[7]);
    r[9] = op_scat(r[5], r[8]);
    r[10] = op_scat(r[4], r[9]);
    r[11] = op_scat(r[3], r[10]);
    r[12] = op_scat(r[2], r[11]);
    r[13] = op_scat(r[1], r[12]);
    r[14] = op_scat(r[0], r[13]);
    BODY_out = r[14]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n55(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[6] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n87(a0);
    r[1] = v_proj(r[0], 0u);
    r[2] = v_proj(r[0], 1u);
    r[3] = v_proj(r[0], 2u);
    r[4] = v_proj(r[0], 3u);
    r[5] = bf_n93(r[1], r[2], r[3], r[4]);
    BODY_out = r[5]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n56(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n137(a0, a1, v_i64(32LL));
    BODY_out = r[0]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n57(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[150] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_B22; goto BODY_B23; goto BODY_B24; goto BODY_B25; goto BODY_B26; goto BODY_B27; goto BODY_B28; goto BODY_B29; goto BODY_B30; goto BODY_B31; goto BODY_B32; goto BODY_B33; goto BODY_B34; goto BODY_B35; goto BODY_B36; goto BODY_B37; goto BODY_B38; goto BODY_B39; goto BODY_B40; goto BODY_B41; goto BODY_B42; goto BODY_B43; goto BODY_B44; goto BODY_B45; goto BODY_B46; goto BODY_B47; goto BODY_B48; goto BODY_B49; goto BODY_B50; goto BODY_B51; goto BODY_B52; goto BODY_B53; goto BODY_B54; goto BODY_B55; goto BODY_B56; goto BODY_B57; goto BODY_B58; goto BODY_B59; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool(v_cmp(a2, v_i64(1LL)) == 0);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = bf_n24(a0, a1, a5);
    { ktr_val_t _sv = r[1]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B2: ;
    r[2] = v_bool(v_cmp(a2, v_i64(2LL)) == 0);
    if ((r[2]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B3: ;
    r[3] = v_inj(0u, bp[0]);
    BODY_out = r[3]; goto BODY_EXIT;
BODY_B4: ;
    r[4] = bp[0];
    r[5] = v_proj(r[4], 0u);
    r[6] = v_bytes((const uint8_t*)"", 0u);
    r[7] = v_list(NULL, 0u);
    r[8] = v_proj(r[4], 1u);
    r[9] = v_tup((const ktr_val_t[]){r[5], v_i64(0LL), r[6], r[7], r[8]}, 5u);
    r[10] = v_inj(1u, r[9]);
    { ktr_val_t _t0 = r[10]; bp[0] = _t0; goto BODY_B59; }
BODY_B5: ;
    r[11] = bf_n24(a0, a1, a6);
    { ktr_val_t _sv = r[11]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B7; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B8; }
    default: ktr_fault(); } }
BODY_B6: ;
    r[12] = v_bool(v_cmp(a2, v_i64(48LL)) == 0);
    if ((r[12]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B7: ;
    r[13] = v_inj(0u, bp[0]);
    BODY_out = r[13]; goto BODY_EXIT;
BODY_B8: ;
    r[14] = bp[0];
    r[15] = v_proj(r[14], 0u);
    r[16] = v_bytes((const uint8_t*)"", 0u);
    r[17] = v_list(NULL, 0u);
    r[18] = v_proj(r[14], 1u);
    r[19] = v_tup((const ktr_val_t[]){r[15], v_i64(0LL), r[16], r[17], r[18]}, 5u);
    r[20] = v_inj(1u, r[19]);
    { ktr_val_t _t0 = r[20]; bp[0] = _t0; goto BODY_B59; }
BODY_B9: ;
    r[21] = bf_n15(a0, a1);
    { ktr_val_t _sv = r[21]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B11; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B12; }
    default: ktr_fault(); } }
BODY_B10: ;
    r[22] = v_bool(v_cmp(a2, v_i64(49LL)) == 0);
    if ((r[22]).i != 0)
    { goto BODY_B13; }
    else
    { goto BODY_B14; }
BODY_B11: ;
    r[23] = v_inj(0u, bp[0]);
    BODY_out = r[23]; goto BODY_EXIT;
BODY_B12: ;
    r[24] = bp[0];
    r[25] = v_bytes((const uint8_t*)"", 0u);
    r[26] = v_proj(r[24], 0u);
    r[27] = v_proj(r[24], 1u);
    r[28] = v_tup((const ktr_val_t[]){v_i64(0LL), v_i64(0LL), r[25], r[26], r[27]}, 5u);
    r[29] = v_inj(1u, r[28]);
    { ktr_val_t _t0 = r[29]; bp[0] = _t0; goto BODY_B59; }
BODY_B13: ;
    r[30] = bf_n104(a0, a1);
    { ktr_val_t _sv = r[30]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B15; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B16; }
    default: ktr_fault(); } }
BODY_B14: ;
    r[31] = v_bool(v_cmp(a2, v_i64(50LL)) == 0);
    if ((r[31]).i != 0)
    { goto BODY_B19; }
    else
    { goto BODY_B20; }
BODY_B15: ;
    r[32] = v_inj(0u, bp[0]);
    BODY_out = r[32]; goto BODY_EXIT;
BODY_B16: ;
    r[33] = bp[0];
    r[34] = v_proj(r[33], 1u);
    r[35] = v_list(NULL, 0u);
    r[36] = bf_n45(a0, r[34], v_i64(1LL), r[35], 0LL, 0);
    { ktr_val_t _sv = r[36]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B17; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B18; }
    default: ktr_fault(); } }
BODY_B17: ;
    r[37] = v_inj(0u, bp[0]);
    BODY_out = r[37]; goto BODY_EXIT;
BODY_B18: ;
    r[38] = bp[0];
    r[39] = v_proj(r[33], 0u);
    r[40] = v_bytes((const uint8_t*)"", 0u);
    r[41] = v_proj(r[38], 0u);
    r[42] = v_proj(r[38], 1u);
    r[43] = v_tup((const ktr_val_t[]){r[39], v_i64(0LL), r[40], r[41], r[42]}, 5u);
    r[44] = v_inj(1u, r[43]);
    { ktr_val_t _t0 = r[44]; bp[0] = _t0; goto BODY_B59; }
BODY_B19: ;
    r[45] = bf_n104(a0, a1);
    { ktr_val_t _sv = r[45]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B21; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B22; }
    default: ktr_fault(); } }
BODY_B20: ;
    r[46] = v_bool(v_cmp(a2, v_i64(80LL)) == 0);
    if ((r[46]).i != 0)
    { goto BODY_B27; }
    else
    { goto BODY_B28; }
BODY_B21: ;
    r[47] = v_inj(0u, bp[0]);
    BODY_out = r[47]; goto BODY_EXIT;
BODY_B22: ;
    r[48] = bp[0];
    r[49] = v_proj(r[48], 1u);
    r[50] = bf_n24(a0, r[49], a4);
    { ktr_val_t _sv = r[50]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B23; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B24; }
    default: ktr_fault(); } }
BODY_B23: ;
    r[51] = v_inj(0u, bp[0]);
    BODY_out = r[51]; goto BODY_EXIT;
BODY_B24: ;
    r[52] = bp[0];
    r[53] = v_proj(r[52], 1u);
    r[54] = v_list(NULL, 0u);
    r[55] = bf_n45(a0, r[53], v_i64(1LL), r[54], 0LL, 0);
    { ktr_val_t _sv = r[55]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B25; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B26; }
    default: ktr_fault(); } }
BODY_B25: ;
    r[56] = v_inj(0u, bp[0]);
    BODY_out = r[56]; goto BODY_EXIT;
BODY_B26: ;
    r[57] = bp[0];
    r[58] = v_proj(r[48], 0u);
    r[59] = v_proj(r[52], 0u);
    r[60] = v_bytes((const uint8_t*)"", 0u);
    r[61] = v_proj(r[57], 0u);
    r[62] = v_proj(r[57], 1u);
    r[63] = v_tup((const ktr_val_t[]){r[58], r[59], r[60], r[61], r[62]}, 5u);
    r[64] = v_inj(1u, r[63]);
    { ktr_val_t _t0 = r[64]; bp[0] = _t0; goto BODY_B59; }
BODY_B27: ;
    r[65] = bf_n24(a0, a1, a4);
    { ktr_val_t _sv = r[65]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B29; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B30; }
    default: ktr_fault(); } }
BODY_B28: ;
    r[66] = v_bool(v_cmp(a2, v_i64(81LL)) == 0);
    if ((r[66]).i != 0)
    { goto BODY_B31; }
    else
    { goto BODY_B32; }
BODY_B29: ;
    r[67] = v_inj(0u, bp[0]);
    BODY_out = r[67]; goto BODY_EXIT;
BODY_B30: ;
    r[68] = bp[0];
    r[69] = v_proj(r[68], 0u);
    r[70] = v_bytes((const uint8_t*)"", 0u);
    r[71] = v_list(NULL, 0u);
    r[72] = v_proj(r[68], 1u);
    r[73] = v_tup((const ktr_val_t[]){r[69], v_i64(0LL), r[70], r[71], r[72]}, 5u);
    r[74] = v_inj(1u, r[73]);
    { ktr_val_t _t0 = r[74]; bp[0] = _t0; goto BODY_B59; }
BODY_B31: ;
    r[75] = bf_n24(a0, a1, a4);
    { ktr_val_t _sv = r[75]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B33; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B34; }
    default: ktr_fault(); } }
BODY_B32: ;
    r[76] = v_bool(v_cmp(a2, v_i64(86LL)) == 0);
    if ((r[76]).i != 0)
    { goto BODY_B37; }
    else
    { goto BODY_B38; }
BODY_B33: ;
    r[77] = v_inj(0u, bp[0]);
    BODY_out = r[77]; goto BODY_EXIT;
BODY_B34: ;
    r[78] = bp[0];
    r[79] = v_proj(r[78], 1u);
    r[80] = bf_n15(a0, r[79]);
    { ktr_val_t _sv = r[80]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B35; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B36; }
    default: ktr_fault(); } }
BODY_B35: ;
    r[81] = v_inj(0u, bp[0]);
    BODY_out = r[81]; goto BODY_EXIT;
BODY_B36: ;
    r[82] = bp[0];
    r[83] = v_proj(r[78], 0u);
    r[84] = v_bytes((const uint8_t*)"", 0u);
    r[85] = v_proj(r[82], 0u);
    r[86] = v_proj(r[82], 1u);
    r[87] = v_tup((const ktr_val_t[]){r[83], v_i64(0LL), r[84], r[85], r[86]}, 5u);
    r[88] = v_inj(1u, r[87]);
    { ktr_val_t _t0 = r[88]; bp[0] = _t0; goto BODY_B59; }
BODY_B37: ;
    r[89] = bf_n24(a0, a1, a4);
    { ktr_val_t _sv = r[89]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B39; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B40; }
    default: ktr_fault(); } }
BODY_B38: ;
    r[90] = v_bool(v_cmp(a2, v_i64(96LL)) == 0);
    if ((r[90]).i != 0)
    { goto BODY_B43; }
    else
    { goto BODY_B44; }
BODY_B39: ;
    r[91] = v_inj(0u, bp[0]);
    BODY_out = r[91]; goto BODY_EXIT;
BODY_B40: ;
    r[92] = bp[0];
    r[93] = v_proj(r[92], 1u);
    r[94] = bf_n24(a0, r[93], a4);
    { ktr_val_t _sv = r[94]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B41; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B42; }
    default: ktr_fault(); } }
BODY_B41: ;
    r[95] = v_inj(0u, bp[0]);
    BODY_out = r[95]; goto BODY_EXIT;
BODY_B42: ;
    r[96] = bp[0];
    r[97] = v_proj(r[92], 0u);
    r[98] = v_proj(r[96], 0u);
    r[99] = v_bytes((const uint8_t*)"", 0u);
    r[100] = v_list(NULL, 0u);
    r[101] = v_proj(r[96], 1u);
    r[102] = v_tup((const ktr_val_t[]){r[97], r[98], r[99], r[100], r[101]}, 5u);
    r[103] = v_inj(1u, r[102]);
    { ktr_val_t _t0 = r[103]; bp[0] = _t0; goto BODY_B59; }
BODY_B43: ;
    r[104] = bf_n21(a0, a1);
    { ktr_val_t _sv = r[104]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B45; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B46; }
    default: ktr_fault(); } }
BODY_B44: ;
    r[105] = v_bool(v_cmp(a2, v_i64(127LL)) == 0);
    if ((r[105]).i != 0)
    { goto BODY_B51; }
    else
    { goto BODY_B52; }
BODY_B45: ;
    r[106] = v_inj(0u, bp[0]);
    BODY_out = r[106]; goto BODY_EXIT;
BODY_B46: ;
    r[107] = bp[0];
    r[108] = v_proj(r[107], 0u);
    r[109] = v_proj(r[107], 1u);
    r[110] = bf_n83(a0, r[109], r[108]);
    { ktr_val_t _sv = r[110]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B47; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B48; }
    default: ktr_fault(); } }
BODY_B47: ;
    r[111] = v_inj(0u, bp[0]);
    BODY_out = r[111]; goto BODY_EXIT;
BODY_B48: ;
    r[112] = bp[0];
    r[113] = v_proj(r[112], 2u);
    r[114] = bf_n15(a0, r[113]);
    { ktr_val_t _sv = r[114]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B49; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B50; }
    default: ktr_fault(); } }
BODY_B49: ;
    r[115] = v_inj(0u, bp[0]);
    BODY_out = r[115]; goto BODY_EXIT;
BODY_B50: ;
    r[116] = bp[0];
    r[117] = v_proj(r[112], 0u);
    r[118] = v_proj(r[112], 1u);
    r[119] = v_proj(r[116], 0u);
    r[120] = v_proj(r[116], 1u);
    r[121] = v_tup((const ktr_val_t[]){r[108], r[117], r[118], r[119], r[120]}, 5u);
    r[122] = v_inj(1u, r[121]);
    { ktr_val_t _t0 = r[122]; bp[0] = _t0; goto BODY_B59; }
BODY_B51: ;
    r[123] = bf_n104(a0, a1);
    { ktr_val_t _sv = r[123]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B53; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B54; }
    default: ktr_fault(); } }
BODY_B52: ;
    r[124] = v_str("\165\156\153\156\157\167\156\040\157\160\143\157\144\145\040", 15u);
    r[125] = bf_n2(a2);
    r[126] = v_str("\040\141\164\040", 4u);
    r[127] = bf_n2(a3);
    r[128] = op_scat(r[126], r[127]);
    r[129] = op_scat(r[125], r[128]);
    r[130] = op_scat(r[124], r[129]);
    r[131] = v_inj(0u, r[130]);
    { ktr_val_t _t0 = r[131]; bp[0] = _t0; goto BODY_B59; }
BODY_B53: ;
    r[132] = v_inj(0u, bp[0]);
    BODY_out = r[132]; goto BODY_EXIT;
BODY_B54: ;
    r[133] = bp[0];
    r[134] = v_proj(r[133], 1u);
    r[135] = bf_n24(a0, r[134], a4);
    { ktr_val_t _sv = r[135]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B55; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B56; }
    default: ktr_fault(); } }
BODY_B55: ;
    r[136] = v_inj(0u, bp[0]);
    BODY_out = r[136]; goto BODY_EXIT;
BODY_B56: ;
    r[137] = bp[0];
    r[138] = v_proj(r[137], 1u);
    r[139] = bf_n15(a0, r[138]);
    { ktr_val_t _sv = r[139]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B57; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B58; }
    default: ktr_fault(); } }
BODY_B57: ;
    r[140] = v_inj(0u, bp[0]);
    BODY_out = r[140]; goto BODY_EXIT;
BODY_B58: ;
    r[141] = bp[0];
    r[142] = v_proj(r[133], 0u);
    r[143] = v_proj(r[137], 0u);
    r[144] = v_bytes((const uint8_t*)"", 0u);
    r[145] = v_proj(r[141], 0u);
    r[146] = v_proj(r[141], 1u);
    r[147] = v_tup((const ktr_val_t[]){r[142], r[143], r[144], r[145], r[146]}, 5u);
    r[148] = v_inj(1u, r[147]);
    { ktr_val_t _t0 = r[148]; bp[0] = _t0; goto BODY_B59; }
BODY_B59: ;
    r[149] = bp[0];
    BODY_out = r[149]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n58(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, v_i64(0LL));
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[12] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i <= (v_i64(0LL)).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_tup((const ktr_val_t[]){a3, a1}, 2u);
    r[2] = v_inj(1u, r[1]);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B5; }
BODY_B2: ;
    r[3] = bf_n64(a0, a1);
    { ktr_val_t _sv = r[3]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[4] = v_inj(0u, bp[0]);
    BODY_out = r[4]; goto BODY_EXIT;
BODY_B4: ;
    r[5] = bp[0];
    r[6] = v_proj(r[5], 1u);
    r[7] = op_wsub(a2, v_i64(1LL));
    r[8] = v_proj(r[5], 0u);
    r[9] = op_lpush(a3, r[8]);
    r[10] = bf_n58(a0, r[6], r[7], r[9], fdec, 1);
    { ktr_val_t _t0 = r[10]; bp[0] = _t0; goto BODY_B5; }
BODY_B5: ;
    r[11] = bp[0];
    BODY_out = r[11]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n59(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, v_i64(0LL));
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[13] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i <= (v_i64(0LL)).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_inj(1u, a1);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B7; }
BODY_B2: ;
    r[2] = bf_n24(a0, a1, a3);
    { ktr_val_t _sv = r[2]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[3] = v_inj(0u, bp[0]);
    BODY_out = r[3]; goto BODY_EXIT;
BODY_B4: ;
    r[4] = bp[0];
    r[5] = v_proj(r[4], 1u);
    r[6] = bf_n24(a0, r[5], a4);
    { ktr_val_t _sv = r[6]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B5: ;
    r[7] = v_inj(0u, bp[0]);
    BODY_out = r[7]; goto BODY_EXIT;
BODY_B6: ;
    r[8] = bp[0];
    r[9] = v_proj(r[8], 1u);
    r[10] = op_wsub(a2, v_i64(1LL));
    r[11] = bf_n59(a0, r[9], r[10], a3, a4, fdec, 1);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[12] = bp[0];
    BODY_out = r[12]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n60(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[7] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool(v_cmp(a0, v_i64(32LL)) == 0);
    r[1] = v_bool(v_cmp(a0, v_i64(9LL)) == 0);
    r[2] = v_bool(((r[0]).i != 0) || ((r[1]).i != 0));
    r[3] = v_bool(v_cmp(a0, v_i64(10LL)) == 0);
    r[4] = v_bool(((r[2]).i != 0) || ((r[3]).i != 0));
    r[5] = v_bool(v_cmp(a0, v_i64(13LL)) == 0);
    r[6] = v_bool(((r[4]).i != 0) || ((r[5]).i != 0));
    BODY_out = r[6]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n61(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[9] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((int64_t)(a0).len);
    r[1] = v_bool(v_cmp(r[0], v_i64(0LL)) == 0);
    if ((r[1]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[2] = v_str("\133\135", 2u);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[3] = v_str("\133", 1u);
    r[4] = bf_n138(a0, v_i64(0LL), r[0], 0LL, 0);
    r[5] = v_str("\135", 1u);
    r[6] = op_scat(r[4], r[5]);
    r[7] = op_scat(r[3], r[6]);
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[8] = bp[0];
    BODY_out = r[8]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n62(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a3, a2);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[12] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i >= (a3).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = a4; bp[0] = _t0; goto BODY_B7; }
BODY_B2: ;
    r[1] = op_lget(a1, a2);
    { ktr_val_t _sv = r[1]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B4; }
BODY_B4: ;
    r[2] = bp[0];
    r[3] = op_lget(a0, r[2]);
    { ktr_val_t _sv = r[3]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B5: ;
    r[4] = v_list(NULL, 0u);
    r[5] = v_tup((const ktr_val_t[]){v_i64(0LL), r[4]}, 2u);
    { ktr_val_t _t0 = r[5]; bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[6] = bp[0];
    r[7] = v_proj(r[6], 0u);
    r[8] = op_wadd(a2, v_i64(1LL));
    r[9] = op_lpush(a4, r[7]);
    r[10] = bf_n62(a0, a1, r[8], a3, r[9], fdec, 1);
    { ktr_val_t _t0 = r[10]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[11] = bp[0];
    BODY_out = r[11]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n63(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[8] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_str("\060\061\062\063\064\065\066\067\070\071\141\142\143\144\145\146", 16u);
    r[1] = v_i64((a0).i & (v_i64(15LL)).i);
    r[2] = op_wadd(r[1], v_i64(1LL));
    r[3] = op_sslice(r[0], r[1], r[2]);
    { ktr_val_t _sv = r[3]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B1; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B2; }
    default: ktr_fault(); } }
BODY_B1: ;
    r[4] = bp[0];
    r[5] = v_str("\060", 1u);
    { ktr_val_t _t0 = r[5]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[6] = bp[0];
    { ktr_val_t _t0 = r[6]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[7] = bp[0];
    BODY_out = r[7]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n64(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[13] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n104(a0, a1);
    { ktr_val_t _sv = r[0]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B1; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B2; }
    default: ktr_fault(); } }
BODY_B1: ;
    r[1] = v_inj(0u, bp[0]);
    BODY_out = r[1]; goto BODY_EXIT;
BODY_B2: ;
    r[2] = bp[0];
    r[3] = v_proj(r[2], 1u);
    r[4] = bf_n15(a0, r[3]);
    { ktr_val_t _sv = r[4]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[5] = v_inj(0u, bp[0]);
    BODY_out = r[5]; goto BODY_EXIT;
BODY_B4: ;
    r[6] = bp[0];
    r[7] = v_proj(r[2], 0u);
    r[8] = v_proj(r[6], 0u);
    r[9] = v_tup((const ktr_val_t[]){r[7], r[8]}, 2u);
    r[10] = v_proj(r[6], 1u);
    r[11] = v_tup((const ktr_val_t[]){r[9], r[10]}, 2u);
    r[12] = v_inj(1u, r[11]);
    BODY_out = r[12]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n65(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[6] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n87(a0);
    r[1] = v_proj(r[0], 0u);
    r[2] = v_proj(r[0], 1u);
    r[3] = v_proj(r[0], 2u);
    r[4] = v_proj(r[0], 3u);
    r[5] = bf_n91(r[1], r[2], r[3], r[4]);
    BODY_out = r[5]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n66(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a5, a4);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[27] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a4).i >= (a5).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_inj(1u, v_unit());
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B16; }
BODY_B2: ;
    r[2] = op_lget(a3, a4);
    { ktr_val_t _sv = r[2]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[3] = v_list(NULL, 0u);
    r[4] = v_tup((const ktr_val_t[]){v_i64(0LL), r[3]}, 2u);
    { ktr_val_t _t0 = r[4]; bp[0] = _t0; goto BODY_B4; }
BODY_B4: ;
    r[5] = bp[0];
    r[6] = v_proj(r[5], 0u);
    r[7] = v_proj(r[5], 1u);
    r[8] = v_i64((int64_t)(r[7]).len);
    r[9] = v_bool((r[6]).i >= (a1).i);
    if ((r[9]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[10] = v_str("\165\156\153\156\157\167\156\040\142\154\157\143\153", 13u);
    r[11] = v_inj(0u, r[10]);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B15; }
BODY_B6: ;
    r[12] = op_lget(a0, r[6]);
    { ktr_val_t _sv = r[12]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B7; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B8; }
    default: ktr_fault(); } }
BODY_B7: ;
    r[13] = bf_n123();
    { ktr_val_t _t0 = r[13]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[14] = bp[0];
    r[15] = v_bool(v_cmp(a2, v_i64(3LL)) == 0);
    if ((r[15]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B11; }
BODY_B10: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B11; }
BODY_B11: ;
    r[16] = bp[0];
    r[17] = v_proj(r[14], 1u);
    r[18] = op_wadd(r[8], r[16]);
    r[19] = v_bool(v_cmp(r[17], r[18]) != 0);
    if ((r[19]).i != 0)
    { goto BODY_B12; }
    else
    { goto BODY_B13; }
BODY_B12: ;
    r[20] = v_str("\145\144\147\145\040\141\162\147\165\155\145\156\164\163", 14u);
    r[21] = v_inj(0u, r[20]);
    { ktr_val_t _t0 = r[21]; bp[0] = _t0; goto BODY_B14; }
BODY_B13: ;
    r[22] = op_wadd(a4, v_i64(1LL));
    r[23] = bf_n66(a0, a1, a2, a3, r[22], a5, fdec, 1);
    { ktr_val_t _t0 = r[23]; bp[0] = _t0; goto BODY_B14; }
BODY_B14: ;
    r[24] = bp[0];
    { ktr_val_t _t0 = r[24]; bp[0] = _t0; goto BODY_B15; }
BODY_B15: ;
    r[25] = bp[0];
    { ktr_val_t _t0 = r[25]; bp[0] = _t0; goto BODY_B16; }
BODY_B16: ;
    r[26] = bp[0];
    BODY_out = r[26]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n67(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[29] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i < (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = bf_n106(a0, a1);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    { ktr_val_t _t0 = v_i64(-1LL); bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[2] = bp[0];
    r[3] = v_bool((r[2]).i >= (v_i64(48LL)).i);
    r[4] = v_bool((r[2]).i <= (v_i64(57LL)).i);
    r[5] = v_bool(((r[3]).i != 0) && ((r[4]).i != 0));
    if ((r[5]).i != 0)
    { goto BODY_B4; }
    else
    { goto BODY_B5; }
BODY_B4: ;
    r[6] = op_wsub(r[2], v_i64(48LL));
    if ((a3).i != 0)
    { goto BODY_B6; }
    else
    { goto BODY_B7; }
BODY_B5: ;
    r[7] = v_bool(!(a5).i);
    if ((r[7]).i != 0)
    { goto BODY_B12; }
    else
    { goto BODY_B13; }
BODY_B6: ;
    { ktr_val_t _t0 = v_i64(8LL); bp[0] = _t0; goto BODY_B8; }
BODY_B7: ;
    { ktr_val_t _t0 = v_i64(7LL); bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[8] = bp[0];
    r[9] = v_bool((a4).i < (v_i64(-922337203685477580LL)).i);
    r[10] = v_bool(v_cmp(a4, v_i64(-922337203685477580LL)) == 0);
    r[11] = v_bool((r[6]).i > (r[8]).i);
    r[12] = v_bool(((r[10]).i != 0) && ((r[11]).i != 0));
    r[13] = v_bool(((r[9]).i != 0) || ((r[12]).i != 0));
    if ((r[13]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    r[14] = v_str("\151\156\164\145\147\145\162\040\157\166\145\162\146\154\157\167\040\151\156\040\151\156\160\165\164", 25u);
    r[15] = v_inj(0u, r[14]);
    { ktr_val_t _t0 = r[15]; bp[0] = _t0; goto BODY_B11; }
BODY_B10: ;
    r[16] = op_wadd(a1, v_i64(1LL));
    r[17] = op_wmul(a4, v_i64(10LL));
    r[18] = op_wsub(r[17], r[6]);
    r[19] = bf_n67(a0, r[16], a2, a3, r[18], v_bool(1), fdec, 1);
    { ktr_val_t _t0 = r[19]; bp[0] = _t0; goto BODY_B11; }
BODY_B11: ;
    r[20] = bp[0];
    { ktr_val_t _t0 = r[20]; bp[0] = _t0; goto BODY_B18; }
BODY_B12: ;
    r[21] = v_str("\145\170\160\145\143\164\145\144\040\151\156\164\145\147\145\162\040\151\156\040\151\156\160\165\164", 25u);
    r[22] = v_inj(0u, r[21]);
    { ktr_val_t _t0 = r[22]; bp[0] = _t0; goto BODY_B17; }
BODY_B13: ;
    if ((a3).i != 0)
    { goto BODY_B14; }
    else
    { goto BODY_B15; }
BODY_B14: ;
    { ktr_val_t _t0 = a4; bp[0] = _t0; goto BODY_B16; }
BODY_B15: ;
    r[23] = op_wsub(v_i64(0LL), a4);
    { ktr_val_t _t0 = r[23]; bp[0] = _t0; goto BODY_B16; }
BODY_B16: ;
    r[24] = bp[0];
    r[25] = v_tup((const ktr_val_t[]){r[24], a1}, 2u);
    r[26] = v_inj(1u, r[25]);
    { ktr_val_t _t0 = r[26]; bp[0] = _t0; goto BODY_B17; }
BODY_B17: ;
    r[27] = bp[0];
    { ktr_val_t _t0 = r[27]; bp[0] = _t0; goto BODY_B18; }
BODY_B18: ;
    r[28] = bp[0];
    BODY_out = r[28]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n68(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, v_i64(0LL));
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[25] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i <= (v_i64(0LL)).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_inj(1u, a1);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B12; }
BODY_B2: ;
    r[2] = bf_n18(a0, a1);
    { ktr_val_t _sv = r[2]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[3] = v_inj(0u, bp[0]);
    BODY_out = r[3]; goto BODY_EXIT;
BODY_B4: ;
    r[4] = bp[0];
    r[5] = v_proj(r[4], 0u);
    r[6] = v_bool(!(r[5]).i);
    if ((r[6]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[7] = v_proj(r[4], 1u);
    r[8] = op_wsub(a2, v_i64(1LL));
    r[9] = bf_n68(a0, r[7], r[8], fdec, 1);
    { ktr_val_t _t0 = r[9]; bp[0] = _t0; goto BODY_B11; }
BODY_B6: ;
    r[10] = v_proj(r[4], 1u);
    r[11] = bf_n81(a0, r[10]);
    { ktr_val_t _sv = r[11]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B7; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B8; }
    default: ktr_fault(); } }
BODY_B7: ;
    r[12] = v_inj(0u, bp[0]);
    BODY_out = r[12]; goto BODY_EXIT;
BODY_B8: ;
    r[13] = bp[0];
    r[14] = v_proj(r[13], 1u);
    r[15] = v_proj(r[13], 0u);
    r[16] = op_wmul(r[15], v_i64(8LL));
    r[17] = bf_n137(a0, r[14], r[16]);
    { ktr_val_t _sv = r[17]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B9; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B10; }
    default: ktr_fault(); } }
BODY_B9: ;
    r[18] = v_inj(0u, bp[0]);
    BODY_out = r[18]; goto BODY_EXIT;
BODY_B10: ;
    r[19] = bp[0];
    r[20] = v_proj(r[19], 1u);
    r[21] = op_wsub(a2, v_i64(1LL));
    r[22] = bf_n68(a0, r[20], r[21], fdec, 1);
    { ktr_val_t _t0 = r[22]; bp[0] = _t0; goto BODY_B11; }
BODY_B11: ;
    r[23] = bp[0];
    { ktr_val_t _t0 = r[23]; bp[0] = _t0; goto BODY_B12; }
BODY_B12: ;
    r[24] = bp[0];
    BODY_out = r[24]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n69(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[17] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i >= (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_str("", 0u);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B8; }
BODY_B2: ;
    r[2] = op_wadd(a1, v_i64(1LL));
    r[3] = v_bool(v_cmp(r[2], a2) == 0);
    if ((r[3]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[4] = op_lget(a0, a1);
    { ktr_val_t _sv = r[4]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B4: ;
    r[5] = op_wsub(a2, a1);
    r[6] = op_ushr(r[5], v_i64(1LL));
    r[7] = op_wadd(a1, r[6]);
    r[8] = bf_n69(a0, a1, r[7], fdec, 1);
    r[9] = v_str("\054\040", 2u);
    r[10] = bf_n69(a0, r[7], a2, fdec, 1);
    r[11] = op_scat(r[9], r[10]);
    r[12] = op_scat(r[8], r[11]);
    { ktr_val_t _t0 = r[12]; bp[0] = _t0; goto BODY_B7; }
BODY_B5: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[13] = bp[0];
    r[14] = bf_n2(r[13]);
    { ktr_val_t _t0 = r[14]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[15] = bp[0];
    { ktr_val_t _t0 = r[15]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[16] = bp[0];
    BODY_out = r[16]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n70(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[47] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_B22; goto BODY_B23; goto BODY_B24; goto BODY_B25; goto BODY_B26; goto BODY_B27; goto BODY_B28; goto BODY_B29; goto BODY_B30; goto BODY_B31; goto BODY_B32; goto BODY_B33; goto BODY_B34; goto BODY_B35; goto BODY_B36; goto BODY_B37; goto BODY_B38; goto BODY_B39; goto BODY_B40; goto BODY_B41; goto BODY_B42; goto BODY_B43; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool(v_cmp(a0, v_i64(16LL)) == 0);
    r[1] = v_bool(v_cmp(a0, v_i64(22LL)) == 0);
    r[2] = v_bool(((r[0]).i != 0) || ((r[1]).i != 0));
    if ((r[2]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[3] = op_wadd(a1, a2);
    { ktr_val_t _t0 = r[3]; bp[0] = _t0; goto BODY_B43; }
BODY_B2: ;
    r[4] = v_bool(v_cmp(a0, v_i64(17LL)) == 0);
    r[5] = v_bool(v_cmp(a0, v_i64(23LL)) == 0);
    r[6] = v_bool(((r[4]).i != 0) || ((r[5]).i != 0));
    if ((r[6]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[7] = op_wsub(a1, a2);
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B43; }
BODY_B4: ;
    r[8] = v_bool(v_cmp(a0, v_i64(18LL)) == 0);
    r[9] = v_bool(v_cmp(a0, v_i64(24LL)) == 0);
    r[10] = v_bool(((r[8]).i != 0) || ((r[9]).i != 0));
    if ((r[10]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[11] = op_wmul(a1, a2);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B43; }
BODY_B6: ;
    r[12] = v_bool(v_cmp(a0, v_i64(19LL)) == 0);
    if ((r[12]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    r[13] = v_bool((a2).i > (v_i64(0LL)).i);
    if ((r[13]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B8: ;
    r[14] = v_bool(v_cmp(a0, v_i64(20LL)) == 0);
    if ((r[14]).i != 0)
    { goto BODY_B18; }
    else
    { goto BODY_B19; }
BODY_B9: ;
    r[15] = op_div(a1, a2);
    { ktr_val_t _t0 = r[15]; bp[0] = _t0; goto BODY_B17; }
BODY_B10: ;
    r[16] = v_bool((a2).i < (v_i64(-1LL)).i);
    if ((r[16]).i != 0)
    { goto BODY_B11; }
    else
    { goto BODY_B12; }
BODY_B11: ;
    r[17] = op_div(a1, a2);
    { ktr_val_t _t0 = r[17]; bp[0] = _t0; goto BODY_B17; }
BODY_B12: ;
    r[18] = v_bool(v_cmp(a2, v_i64(0LL)) == 0);
    if ((r[18]).i != 0)
    { goto BODY_B13; }
    else
    { goto BODY_B14; }
BODY_B13: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B17; }
BODY_B14: ;
    r[19] = v_bool((a1).i > (v_i64(-9223372036854775807LL - 1LL)).i);
    if ((r[19]).i != 0)
    { goto BODY_B15; }
    else
    { goto BODY_B16; }
BODY_B15: ;
    r[20] = op_sub(v_i64(0LL), a1);
    { ktr_val_t _t0 = r[20]; bp[0] = _t0; goto BODY_B17; }
BODY_B16: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B17; }
BODY_B17: ;
    r[21] = bp[0];
    { ktr_val_t _t0 = r[21]; bp[0] = _t0; goto BODY_B43; }
BODY_B18: ;
    r[22] = v_bool((a2).i > (v_i64(0LL)).i);
    if ((r[22]).i != 0)
    { goto BODY_B20; }
    else
    { goto BODY_B21; }
BODY_B19: ;
    r[23] = v_bool(v_cmp(a0, v_i64(21LL)) == 0);
    if ((r[23]).i != 0)
    { goto BODY_B29; }
    else
    { goto BODY_B30; }
BODY_B20: ;
    r[24] = op_mod(a1, a2);
    { ktr_val_t _t0 = r[24]; bp[0] = _t0; goto BODY_B28; }
BODY_B21: ;
    r[25] = v_bool((a2).i < (v_i64(-1LL)).i);
    if ((r[25]).i != 0)
    { goto BODY_B22; }
    else
    { goto BODY_B23; }
BODY_B22: ;
    r[26] = op_mod(a1, a2);
    { ktr_val_t _t0 = r[26]; bp[0] = _t0; goto BODY_B28; }
BODY_B23: ;
    r[27] = v_bool(v_cmp(a2, v_i64(0LL)) == 0);
    if ((r[27]).i != 0)
    { goto BODY_B24; }
    else
    { goto BODY_B25; }
BODY_B24: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B28; }
BODY_B25: ;
    r[28] = v_bool((a1).i > (v_i64(-9223372036854775807LL - 1LL)).i);
    if ((r[28]).i != 0)
    { goto BODY_B26; }
    else
    { goto BODY_B27; }
BODY_B26: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B28; }
BODY_B27: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B28; }
BODY_B28: ;
    r[29] = bp[0];
    { ktr_val_t _t0 = r[29]; bp[0] = _t0; goto BODY_B43; }
BODY_B29: ;
    r[30] = op_wsub(v_i64(0LL), a1);
    { ktr_val_t _t0 = r[30]; bp[0] = _t0; goto BODY_B43; }
BODY_B30: ;
    r[31] = v_bool(v_cmp(a0, v_i64(25LL)) == 0);
    if ((r[31]).i != 0)
    { goto BODY_B31; }
    else
    { goto BODY_B32; }
BODY_B31: ;
    r[32] = v_i64((a1).i & (a2).i);
    { ktr_val_t _t0 = r[32]; bp[0] = _t0; goto BODY_B43; }
BODY_B32: ;
    r[33] = v_bool(v_cmp(a0, v_i64(26LL)) == 0);
    if ((r[33]).i != 0)
    { goto BODY_B33; }
    else
    { goto BODY_B34; }
BODY_B33: ;
    r[34] = v_i64((a1).i | (a2).i);
    { ktr_val_t _t0 = r[34]; bp[0] = _t0; goto BODY_B43; }
BODY_B34: ;
    r[35] = v_bool(v_cmp(a0, v_i64(27LL)) == 0);
    if ((r[35]).i != 0)
    { goto BODY_B35; }
    else
    { goto BODY_B36; }
BODY_B35: ;
    r[36] = v_i64((a1).i ^ (a2).i);
    { ktr_val_t _t0 = r[36]; bp[0] = _t0; goto BODY_B43; }
BODY_B36: ;
    r[37] = v_bool(v_cmp(a0, v_i64(28LL)) == 0);
    if ((r[37]).i != 0)
    { goto BODY_B37; }
    else
    { goto BODY_B38; }
BODY_B37: ;
    r[38] = v_i64((a2).i & (v_i64(63LL)).i);
    r[39] = op_shl(a1, r[38]);
    { ktr_val_t _t0 = r[39]; bp[0] = _t0; goto BODY_B43; }
BODY_B38: ;
    r[40] = v_bool(v_cmp(a0, v_i64(29LL)) == 0);
    if ((r[40]).i != 0)
    { goto BODY_B39; }
    else
    { goto BODY_B40; }
BODY_B39: ;
    r[41] = v_i64((a2).i & (v_i64(63LL)).i);
    r[42] = op_shr(a1, r[41]);
    { ktr_val_t _t0 = r[42]; bp[0] = _t0; goto BODY_B43; }
BODY_B40: ;
    r[43] = v_bool(v_cmp(a0, v_i64(30LL)) == 0);
    if ((r[43]).i != 0)
    { goto BODY_B41; }
    else
    { goto BODY_B42; }
BODY_B41: ;
    r[44] = v_i64((a2).i & (v_i64(63LL)).i);
    r[45] = op_ushr(a1, r[44]);
    { ktr_val_t _t0 = r[45]; bp[0] = _t0; goto BODY_B43; }
BODY_B42: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B43; }
BODY_B43: ;
    r[46] = bp[0];
    BODY_out = r[46]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n71(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[65] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_B22; goto BODY_B23; goto BODY_B24; goto BODY_B25; goto BODY_B26; goto BODY_B27; goto BODY_B28; goto BODY_B29; goto BODY_B30; goto BODY_B31; goto BODY_B32; goto BODY_B33; goto BODY_B34; goto BODY_B35; goto BODY_B36; goto BODY_B37; goto BODY_B38; goto BODY_B39; goto BODY_B40; goto BODY_B41; goto BODY_B42; goto BODY_B43; goto BODY_B44; goto BODY_B45; goto BODY_B46; goto BODY_B47; goto BODY_B48; goto BODY_B49; goto BODY_B50; goto BODY_B51; goto BODY_B52; goto BODY_B53; goto BODY_B54; goto BODY_B55; goto BODY_B56; goto BODY_B57; goto BODY_B58; goto BODY_B59; goto BODY_B60; goto BODY_B61; goto BODY_B62; goto BODY_B63; goto BODY_B64; goto BODY_B65; goto BODY_B66; goto BODY_B67; goto BODY_B68; goto BODY_B69; goto BODY_B70; goto BODY_B71; goto BODY_B72; goto BODY_B73; goto BODY_B74; goto BODY_B75; goto BODY_B76; goto BODY_B77; goto BODY_B78; goto BODY_B79; goto BODY_B80; goto BODY_B81; goto BODY_B82; goto BODY_B83; goto BODY_B84; goto BODY_B85; goto BODY_B86; goto BODY_B87; goto BODY_B88; goto BODY_B89; goto BODY_B90; goto BODY_B91; goto BODY_B92; goto BODY_B93; goto BODY_B94; goto BODY_B95; goto BODY_B96; goto BODY_B97; goto BODY_B98; goto BODY_B99; goto BODY_B100; goto BODY_B101; goto BODY_B102; goto BODY_B103; goto BODY_B104; goto BODY_B105; goto BODY_B106; goto BODY_B107; goto BODY_B108; goto BODY_B109; goto BODY_B110; goto BODY_B111; goto BODY_B112; goto BODY_B113; goto BODY_B114; goto BODY_B115; goto BODY_B116; goto BODY_B117; goto BODY_B118; goto BODY_B119; goto BODY_B120; goto BODY_B121; goto BODY_B122; goto BODY_B123; goto BODY_B124; goto BODY_B125; goto BODY_B126; goto BODY_B127; goto BODY_B128; goto BODY_B129; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool(v_cmp(a0, v_i64(0LL)) == 0);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = v_i64(1116352408LL); bp[0] = _t0; goto BODY_B129; }
BODY_B2: ;
    r[1] = v_bool(v_cmp(a0, v_i64(1LL)) == 0);
    if ((r[1]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    { ktr_val_t _t0 = v_i64(1899447441LL); bp[0] = _t0; goto BODY_B129; }
BODY_B4: ;
    r[2] = v_bool(v_cmp(a0, v_i64(2LL)) == 0);
    if ((r[2]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    { ktr_val_t _t0 = v_i64(3049323471LL); bp[0] = _t0; goto BODY_B129; }
BODY_B6: ;
    r[3] = v_bool(v_cmp(a0, v_i64(3LL)) == 0);
    if ((r[3]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    { ktr_val_t _t0 = v_i64(3921009573LL); bp[0] = _t0; goto BODY_B129; }
BODY_B8: ;
    r[4] = v_bool(v_cmp(a0, v_i64(4LL)) == 0);
    if ((r[4]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    { ktr_val_t _t0 = v_i64(961987163LL); bp[0] = _t0; goto BODY_B129; }
BODY_B10: ;
    r[5] = v_bool(v_cmp(a0, v_i64(5LL)) == 0);
    if ((r[5]).i != 0)
    { goto BODY_B11; }
    else
    { goto BODY_B12; }
BODY_B11: ;
    { ktr_val_t _t0 = v_i64(1508970993LL); bp[0] = _t0; goto BODY_B129; }
BODY_B12: ;
    r[6] = v_bool(v_cmp(a0, v_i64(6LL)) == 0);
    if ((r[6]).i != 0)
    { goto BODY_B13; }
    else
    { goto BODY_B14; }
BODY_B13: ;
    { ktr_val_t _t0 = v_i64(2453635748LL); bp[0] = _t0; goto BODY_B129; }
BODY_B14: ;
    r[7] = v_bool(v_cmp(a0, v_i64(7LL)) == 0);
    if ((r[7]).i != 0)
    { goto BODY_B15; }
    else
    { goto BODY_B16; }
BODY_B15: ;
    { ktr_val_t _t0 = v_i64(2870763221LL); bp[0] = _t0; goto BODY_B129; }
BODY_B16: ;
    r[8] = v_bool(v_cmp(a0, v_i64(8LL)) == 0);
    if ((r[8]).i != 0)
    { goto BODY_B17; }
    else
    { goto BODY_B18; }
BODY_B17: ;
    { ktr_val_t _t0 = v_i64(3624381080LL); bp[0] = _t0; goto BODY_B129; }
BODY_B18: ;
    r[9] = v_bool(v_cmp(a0, v_i64(9LL)) == 0);
    if ((r[9]).i != 0)
    { goto BODY_B19; }
    else
    { goto BODY_B20; }
BODY_B19: ;
    { ktr_val_t _t0 = v_i64(310598401LL); bp[0] = _t0; goto BODY_B129; }
BODY_B20: ;
    r[10] = v_bool(v_cmp(a0, v_i64(10LL)) == 0);
    if ((r[10]).i != 0)
    { goto BODY_B21; }
    else
    { goto BODY_B22; }
BODY_B21: ;
    { ktr_val_t _t0 = v_i64(607225278LL); bp[0] = _t0; goto BODY_B129; }
BODY_B22: ;
    r[11] = v_bool(v_cmp(a0, v_i64(11LL)) == 0);
    if ((r[11]).i != 0)
    { goto BODY_B23; }
    else
    { goto BODY_B24; }
BODY_B23: ;
    { ktr_val_t _t0 = v_i64(1426881987LL); bp[0] = _t0; goto BODY_B129; }
BODY_B24: ;
    r[12] = v_bool(v_cmp(a0, v_i64(12LL)) == 0);
    if ((r[12]).i != 0)
    { goto BODY_B25; }
    else
    { goto BODY_B26; }
BODY_B25: ;
    { ktr_val_t _t0 = v_i64(1925078388LL); bp[0] = _t0; goto BODY_B129; }
BODY_B26: ;
    r[13] = v_bool(v_cmp(a0, v_i64(13LL)) == 0);
    if ((r[13]).i != 0)
    { goto BODY_B27; }
    else
    { goto BODY_B28; }
BODY_B27: ;
    { ktr_val_t _t0 = v_i64(2162078206LL); bp[0] = _t0; goto BODY_B129; }
BODY_B28: ;
    r[14] = v_bool(v_cmp(a0, v_i64(14LL)) == 0);
    if ((r[14]).i != 0)
    { goto BODY_B29; }
    else
    { goto BODY_B30; }
BODY_B29: ;
    { ktr_val_t _t0 = v_i64(2614888103LL); bp[0] = _t0; goto BODY_B129; }
BODY_B30: ;
    r[15] = v_bool(v_cmp(a0, v_i64(15LL)) == 0);
    if ((r[15]).i != 0)
    { goto BODY_B31; }
    else
    { goto BODY_B32; }
BODY_B31: ;
    { ktr_val_t _t0 = v_i64(3248222580LL); bp[0] = _t0; goto BODY_B129; }
BODY_B32: ;
    r[16] = v_bool(v_cmp(a0, v_i64(16LL)) == 0);
    if ((r[16]).i != 0)
    { goto BODY_B33; }
    else
    { goto BODY_B34; }
BODY_B33: ;
    { ktr_val_t _t0 = v_i64(3835390401LL); bp[0] = _t0; goto BODY_B129; }
BODY_B34: ;
    r[17] = v_bool(v_cmp(a0, v_i64(17LL)) == 0);
    if ((r[17]).i != 0)
    { goto BODY_B35; }
    else
    { goto BODY_B36; }
BODY_B35: ;
    { ktr_val_t _t0 = v_i64(4022224774LL); bp[0] = _t0; goto BODY_B129; }
BODY_B36: ;
    r[18] = v_bool(v_cmp(a0, v_i64(18LL)) == 0);
    if ((r[18]).i != 0)
    { goto BODY_B37; }
    else
    { goto BODY_B38; }
BODY_B37: ;
    { ktr_val_t _t0 = v_i64(264347078LL); bp[0] = _t0; goto BODY_B129; }
BODY_B38: ;
    r[19] = v_bool(v_cmp(a0, v_i64(19LL)) == 0);
    if ((r[19]).i != 0)
    { goto BODY_B39; }
    else
    { goto BODY_B40; }
BODY_B39: ;
    { ktr_val_t _t0 = v_i64(604807628LL); bp[0] = _t0; goto BODY_B129; }
BODY_B40: ;
    r[20] = v_bool(v_cmp(a0, v_i64(20LL)) == 0);
    if ((r[20]).i != 0)
    { goto BODY_B41; }
    else
    { goto BODY_B42; }
BODY_B41: ;
    { ktr_val_t _t0 = v_i64(770255983LL); bp[0] = _t0; goto BODY_B129; }
BODY_B42: ;
    r[21] = v_bool(v_cmp(a0, v_i64(21LL)) == 0);
    if ((r[21]).i != 0)
    { goto BODY_B43; }
    else
    { goto BODY_B44; }
BODY_B43: ;
    { ktr_val_t _t0 = v_i64(1249150122LL); bp[0] = _t0; goto BODY_B129; }
BODY_B44: ;
    r[22] = v_bool(v_cmp(a0, v_i64(22LL)) == 0);
    if ((r[22]).i != 0)
    { goto BODY_B45; }
    else
    { goto BODY_B46; }
BODY_B45: ;
    { ktr_val_t _t0 = v_i64(1555081692LL); bp[0] = _t0; goto BODY_B129; }
BODY_B46: ;
    r[23] = v_bool(v_cmp(a0, v_i64(23LL)) == 0);
    if ((r[23]).i != 0)
    { goto BODY_B47; }
    else
    { goto BODY_B48; }
BODY_B47: ;
    { ktr_val_t _t0 = v_i64(1996064986LL); bp[0] = _t0; goto BODY_B129; }
BODY_B48: ;
    r[24] = v_bool(v_cmp(a0, v_i64(24LL)) == 0);
    if ((r[24]).i != 0)
    { goto BODY_B49; }
    else
    { goto BODY_B50; }
BODY_B49: ;
    { ktr_val_t _t0 = v_i64(2554220882LL); bp[0] = _t0; goto BODY_B129; }
BODY_B50: ;
    r[25] = v_bool(v_cmp(a0, v_i64(25LL)) == 0);
    if ((r[25]).i != 0)
    { goto BODY_B51; }
    else
    { goto BODY_B52; }
BODY_B51: ;
    { ktr_val_t _t0 = v_i64(2821834349LL); bp[0] = _t0; goto BODY_B129; }
BODY_B52: ;
    r[26] = v_bool(v_cmp(a0, v_i64(26LL)) == 0);
    if ((r[26]).i != 0)
    { goto BODY_B53; }
    else
    { goto BODY_B54; }
BODY_B53: ;
    { ktr_val_t _t0 = v_i64(2952996808LL); bp[0] = _t0; goto BODY_B129; }
BODY_B54: ;
    r[27] = v_bool(v_cmp(a0, v_i64(27LL)) == 0);
    if ((r[27]).i != 0)
    { goto BODY_B55; }
    else
    { goto BODY_B56; }
BODY_B55: ;
    { ktr_val_t _t0 = v_i64(3210313671LL); bp[0] = _t0; goto BODY_B129; }
BODY_B56: ;
    r[28] = v_bool(v_cmp(a0, v_i64(28LL)) == 0);
    if ((r[28]).i != 0)
    { goto BODY_B57; }
    else
    { goto BODY_B58; }
BODY_B57: ;
    { ktr_val_t _t0 = v_i64(3336571891LL); bp[0] = _t0; goto BODY_B129; }
BODY_B58: ;
    r[29] = v_bool(v_cmp(a0, v_i64(29LL)) == 0);
    if ((r[29]).i != 0)
    { goto BODY_B59; }
    else
    { goto BODY_B60; }
BODY_B59: ;
    { ktr_val_t _t0 = v_i64(3584528711LL); bp[0] = _t0; goto BODY_B129; }
BODY_B60: ;
    r[30] = v_bool(v_cmp(a0, v_i64(30LL)) == 0);
    if ((r[30]).i != 0)
    { goto BODY_B61; }
    else
    { goto BODY_B62; }
BODY_B61: ;
    { ktr_val_t _t0 = v_i64(113926993LL); bp[0] = _t0; goto BODY_B129; }
BODY_B62: ;
    r[31] = v_bool(v_cmp(a0, v_i64(31LL)) == 0);
    if ((r[31]).i != 0)
    { goto BODY_B63; }
    else
    { goto BODY_B64; }
BODY_B63: ;
    { ktr_val_t _t0 = v_i64(338241895LL); bp[0] = _t0; goto BODY_B129; }
BODY_B64: ;
    r[32] = v_bool(v_cmp(a0, v_i64(32LL)) == 0);
    if ((r[32]).i != 0)
    { goto BODY_B65; }
    else
    { goto BODY_B66; }
BODY_B65: ;
    { ktr_val_t _t0 = v_i64(666307205LL); bp[0] = _t0; goto BODY_B129; }
BODY_B66: ;
    r[33] = v_bool(v_cmp(a0, v_i64(33LL)) == 0);
    if ((r[33]).i != 0)
    { goto BODY_B67; }
    else
    { goto BODY_B68; }
BODY_B67: ;
    { ktr_val_t _t0 = v_i64(773529912LL); bp[0] = _t0; goto BODY_B129; }
BODY_B68: ;
    r[34] = v_bool(v_cmp(a0, v_i64(34LL)) == 0);
    if ((r[34]).i != 0)
    { goto BODY_B69; }
    else
    { goto BODY_B70; }
BODY_B69: ;
    { ktr_val_t _t0 = v_i64(1294757372LL); bp[0] = _t0; goto BODY_B129; }
BODY_B70: ;
    r[35] = v_bool(v_cmp(a0, v_i64(35LL)) == 0);
    if ((r[35]).i != 0)
    { goto BODY_B71; }
    else
    { goto BODY_B72; }
BODY_B71: ;
    { ktr_val_t _t0 = v_i64(1396182291LL); bp[0] = _t0; goto BODY_B129; }
BODY_B72: ;
    r[36] = v_bool(v_cmp(a0, v_i64(36LL)) == 0);
    if ((r[36]).i != 0)
    { goto BODY_B73; }
    else
    { goto BODY_B74; }
BODY_B73: ;
    { ktr_val_t _t0 = v_i64(1695183700LL); bp[0] = _t0; goto BODY_B129; }
BODY_B74: ;
    r[37] = v_bool(v_cmp(a0, v_i64(37LL)) == 0);
    if ((r[37]).i != 0)
    { goto BODY_B75; }
    else
    { goto BODY_B76; }
BODY_B75: ;
    { ktr_val_t _t0 = v_i64(1986661051LL); bp[0] = _t0; goto BODY_B129; }
BODY_B76: ;
    r[38] = v_bool(v_cmp(a0, v_i64(38LL)) == 0);
    if ((r[38]).i != 0)
    { goto BODY_B77; }
    else
    { goto BODY_B78; }
BODY_B77: ;
    { ktr_val_t _t0 = v_i64(2177026350LL); bp[0] = _t0; goto BODY_B129; }
BODY_B78: ;
    r[39] = v_bool(v_cmp(a0, v_i64(39LL)) == 0);
    if ((r[39]).i != 0)
    { goto BODY_B79; }
    else
    { goto BODY_B80; }
BODY_B79: ;
    { ktr_val_t _t0 = v_i64(2456956037LL); bp[0] = _t0; goto BODY_B129; }
BODY_B80: ;
    r[40] = v_bool(v_cmp(a0, v_i64(40LL)) == 0);
    if ((r[40]).i != 0)
    { goto BODY_B81; }
    else
    { goto BODY_B82; }
BODY_B81: ;
    { ktr_val_t _t0 = v_i64(2730485921LL); bp[0] = _t0; goto BODY_B129; }
BODY_B82: ;
    r[41] = v_bool(v_cmp(a0, v_i64(41LL)) == 0);
    if ((r[41]).i != 0)
    { goto BODY_B83; }
    else
    { goto BODY_B84; }
BODY_B83: ;
    { ktr_val_t _t0 = v_i64(2820302411LL); bp[0] = _t0; goto BODY_B129; }
BODY_B84: ;
    r[42] = v_bool(v_cmp(a0, v_i64(42LL)) == 0);
    if ((r[42]).i != 0)
    { goto BODY_B85; }
    else
    { goto BODY_B86; }
BODY_B85: ;
    { ktr_val_t _t0 = v_i64(3259730800LL); bp[0] = _t0; goto BODY_B129; }
BODY_B86: ;
    r[43] = v_bool(v_cmp(a0, v_i64(43LL)) == 0);
    if ((r[43]).i != 0)
    { goto BODY_B87; }
    else
    { goto BODY_B88; }
BODY_B87: ;
    { ktr_val_t _t0 = v_i64(3345764771LL); bp[0] = _t0; goto BODY_B129; }
BODY_B88: ;
    r[44] = v_bool(v_cmp(a0, v_i64(44LL)) == 0);
    if ((r[44]).i != 0)
    { goto BODY_B89; }
    else
    { goto BODY_B90; }
BODY_B89: ;
    { ktr_val_t _t0 = v_i64(3516065817LL); bp[0] = _t0; goto BODY_B129; }
BODY_B90: ;
    r[45] = v_bool(v_cmp(a0, v_i64(45LL)) == 0);
    if ((r[45]).i != 0)
    { goto BODY_B91; }
    else
    { goto BODY_B92; }
BODY_B91: ;
    { ktr_val_t _t0 = v_i64(3600352804LL); bp[0] = _t0; goto BODY_B129; }
BODY_B92: ;
    r[46] = v_bool(v_cmp(a0, v_i64(46LL)) == 0);
    if ((r[46]).i != 0)
    { goto BODY_B93; }
    else
    { goto BODY_B94; }
BODY_B93: ;
    { ktr_val_t _t0 = v_i64(4094571909LL); bp[0] = _t0; goto BODY_B129; }
BODY_B94: ;
    r[47] = v_bool(v_cmp(a0, v_i64(47LL)) == 0);
    if ((r[47]).i != 0)
    { goto BODY_B95; }
    else
    { goto BODY_B96; }
BODY_B95: ;
    { ktr_val_t _t0 = v_i64(275423344LL); bp[0] = _t0; goto BODY_B129; }
BODY_B96: ;
    r[48] = v_bool(v_cmp(a0, v_i64(48LL)) == 0);
    if ((r[48]).i != 0)
    { goto BODY_B97; }
    else
    { goto BODY_B98; }
BODY_B97: ;
    { ktr_val_t _t0 = v_i64(430227734LL); bp[0] = _t0; goto BODY_B129; }
BODY_B98: ;
    r[49] = v_bool(v_cmp(a0, v_i64(49LL)) == 0);
    if ((r[49]).i != 0)
    { goto BODY_B99; }
    else
    { goto BODY_B100; }
BODY_B99: ;
    { ktr_val_t _t0 = v_i64(506948616LL); bp[0] = _t0; goto BODY_B129; }
BODY_B100: ;
    r[50] = v_bool(v_cmp(a0, v_i64(50LL)) == 0);
    if ((r[50]).i != 0)
    { goto BODY_B101; }
    else
    { goto BODY_B102; }
BODY_B101: ;
    { ktr_val_t _t0 = v_i64(659060556LL); bp[0] = _t0; goto BODY_B129; }
BODY_B102: ;
    r[51] = v_bool(v_cmp(a0, v_i64(51LL)) == 0);
    if ((r[51]).i != 0)
    { goto BODY_B103; }
    else
    { goto BODY_B104; }
BODY_B103: ;
    { ktr_val_t _t0 = v_i64(883997877LL); bp[0] = _t0; goto BODY_B129; }
BODY_B104: ;
    r[52] = v_bool(v_cmp(a0, v_i64(52LL)) == 0);
    if ((r[52]).i != 0)
    { goto BODY_B105; }
    else
    { goto BODY_B106; }
BODY_B105: ;
    { ktr_val_t _t0 = v_i64(958139571LL); bp[0] = _t0; goto BODY_B129; }
BODY_B106: ;
    r[53] = v_bool(v_cmp(a0, v_i64(53LL)) == 0);
    if ((r[53]).i != 0)
    { goto BODY_B107; }
    else
    { goto BODY_B108; }
BODY_B107: ;
    { ktr_val_t _t0 = v_i64(1322822218LL); bp[0] = _t0; goto BODY_B129; }
BODY_B108: ;
    r[54] = v_bool(v_cmp(a0, v_i64(54LL)) == 0);
    if ((r[54]).i != 0)
    { goto BODY_B109; }
    else
    { goto BODY_B110; }
BODY_B109: ;
    { ktr_val_t _t0 = v_i64(1537002063LL); bp[0] = _t0; goto BODY_B129; }
BODY_B110: ;
    r[55] = v_bool(v_cmp(a0, v_i64(55LL)) == 0);
    if ((r[55]).i != 0)
    { goto BODY_B111; }
    else
    { goto BODY_B112; }
BODY_B111: ;
    { ktr_val_t _t0 = v_i64(1747873779LL); bp[0] = _t0; goto BODY_B129; }
BODY_B112: ;
    r[56] = v_bool(v_cmp(a0, v_i64(56LL)) == 0);
    if ((r[56]).i != 0)
    { goto BODY_B113; }
    else
    { goto BODY_B114; }
BODY_B113: ;
    { ktr_val_t _t0 = v_i64(1955562222LL); bp[0] = _t0; goto BODY_B129; }
BODY_B114: ;
    r[57] = v_bool(v_cmp(a0, v_i64(57LL)) == 0);
    if ((r[57]).i != 0)
    { goto BODY_B115; }
    else
    { goto BODY_B116; }
BODY_B115: ;
    { ktr_val_t _t0 = v_i64(2024104815LL); bp[0] = _t0; goto BODY_B129; }
BODY_B116: ;
    r[58] = v_bool(v_cmp(a0, v_i64(58LL)) == 0);
    if ((r[58]).i != 0)
    { goto BODY_B117; }
    else
    { goto BODY_B118; }
BODY_B117: ;
    { ktr_val_t _t0 = v_i64(2227730452LL); bp[0] = _t0; goto BODY_B129; }
BODY_B118: ;
    r[59] = v_bool(v_cmp(a0, v_i64(59LL)) == 0);
    if ((r[59]).i != 0)
    { goto BODY_B119; }
    else
    { goto BODY_B120; }
BODY_B119: ;
    { ktr_val_t _t0 = v_i64(2361852424LL); bp[0] = _t0; goto BODY_B129; }
BODY_B120: ;
    r[60] = v_bool(v_cmp(a0, v_i64(60LL)) == 0);
    if ((r[60]).i != 0)
    { goto BODY_B121; }
    else
    { goto BODY_B122; }
BODY_B121: ;
    { ktr_val_t _t0 = v_i64(2428436474LL); bp[0] = _t0; goto BODY_B129; }
BODY_B122: ;
    r[61] = v_bool(v_cmp(a0, v_i64(61LL)) == 0);
    if ((r[61]).i != 0)
    { goto BODY_B123; }
    else
    { goto BODY_B124; }
BODY_B123: ;
    { ktr_val_t _t0 = v_i64(2756734187LL); bp[0] = _t0; goto BODY_B129; }
BODY_B124: ;
    r[62] = v_bool(v_cmp(a0, v_i64(62LL)) == 0);
    if ((r[62]).i != 0)
    { goto BODY_B125; }
    else
    { goto BODY_B126; }
BODY_B125: ;
    { ktr_val_t _t0 = v_i64(3204031479LL); bp[0] = _t0; goto BODY_B129; }
BODY_B126: ;
    r[63] = v_bool(v_cmp(a0, v_i64(63LL)) == 0);
    if ((r[63]).i != 0)
    { goto BODY_B127; }
    else
    { goto BODY_B128; }
BODY_B127: ;
    { ktr_val_t _t0 = v_i64(3329325298LL); bp[0] = _t0; goto BODY_B129; }
BODY_B128: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B129; }
BODY_B129: ;
    r[64] = bp[0];
    BODY_out = r[64]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n72(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[27] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n141(a0, a1, a2, 0LL, 0);
    r[1] = v_bool((r[0]).i >= (a2).i);
    if ((r[1]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[2] = v_str("\165\156\145\170\160\145\143\164\145\144\040\105\117\106", 14u);
    r[3] = v_inj(0u, r[2]);
    { ktr_val_t _t0 = r[3]; bp[0] = _t0; goto BODY_B15; }
BODY_B2: ;
    r[4] = bf_n106(a0, r[0]);
    r[5] = v_bool(v_cmp(r[4], v_i64(48LL)) == 0);
    if ((r[5]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[6] = op_wadd(r[0], v_i64(1LL));
    r[7] = v_bool((r[6]).i < (a2).i);
    if ((r[7]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B4: ;
    r[8] = v_bool((r[4]).i >= (v_i64(49LL)).i);
    r[9] = v_bool((r[4]).i <= (v_i64(57LL)).i);
    r[10] = v_bool(((r[8]).i != 0) && ((r[9]).i != 0));
    if ((r[10]).i != 0)
    { goto BODY_B11; }
    else
    { goto BODY_B12; }
BODY_B5: ;
    r[11] = bf_n106(a0, r[6]);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B7; }
BODY_B6: ;
    { ktr_val_t _t0 = v_i64(-1LL); bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[12] = bp[0];
    r[13] = v_bool((r[12]).i >= (v_i64(48LL)).i);
    r[14] = v_bool((r[12]).i <= (v_i64(57LL)).i);
    r[15] = v_bool(((r[13]).i != 0) && ((r[14]).i != 0));
    if ((r[15]).i != 0)
    { goto BODY_B8; }
    else
    { goto BODY_B9; }
BODY_B8: ;
    r[16] = v_str("\154\145\141\144\151\156\147\040\172\145\162\157", 12u);
    r[17] = v_inj(0u, r[16]);
    { ktr_val_t _t0 = r[17]; bp[0] = _t0; goto BODY_B10; }
BODY_B9: ;
    r[18] = v_tup((const ktr_val_t[]){v_i64(0LL), r[6]}, 2u);
    r[19] = v_inj(1u, r[18]);
    { ktr_val_t _t0 = r[19]; bp[0] = _t0; goto BODY_B10; }
BODY_B10: ;
    r[20] = bp[0];
    { ktr_val_t _t0 = r[20]; bp[0] = _t0; goto BODY_B14; }
BODY_B11: ;
    r[21] = bf_n27(a0, r[0], a2, v_i64(0LL), v_bool(0), 0LL, 0);
    { ktr_val_t _t0 = r[21]; bp[0] = _t0; goto BODY_B13; }
BODY_B12: ;
    r[22] = v_str("\145\170\160\145\143\164\145\144\040\165\156\163\151\147\156\145\144\040\151\156\164\145\147\145\162", 25u);
    r[23] = v_inj(0u, r[22]);
    { ktr_val_t _t0 = r[23]; bp[0] = _t0; goto BODY_B13; }
BODY_B13: ;
    r[24] = bp[0];
    { ktr_val_t _t0 = r[24]; bp[0] = _t0; goto BODY_B14; }
BODY_B14: ;
    r[25] = bp[0];
    { ktr_val_t _t0 = r[25]; bp[0] = _t0; goto BODY_B15; }
BODY_B15: ;
    r[26] = bp[0];
    BODY_out = r[26]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n73(void) {
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[17] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bytes((const uint8_t*)"", 0u);
    r[1] = bf_n55(r[0]);
    r[2] = v_str("\145\063\142\060\143\064\064\062\071\070\146\143\061\143\061\064\071\141\146\142\146\064\143\070\071\071\066\146\142\071\062\064\062\067\141\145\064\061\145\064\066\064\071\142\071\063\064\143\141\064\071\065\071\071\061\142\067\070\065\062\142\070\065\065", 64u);
    r[3] = v_bool(v_cmp(r[1], r[2]) == 0);
    r[4] = op_req(r[3]);
    r[5] = v_str("\141\142\143", 3u);
    r[6] = v_bytes((const uint8_t*)(r[5]).ptr, (r[5]).len);
    r[7] = bf_n55(r[6]);
    r[8] = v_str("\142\141\067\070\061\066\142\146\070\146\060\061\143\146\145\141\064\061\064\061\064\060\144\145\065\144\141\145\062\062\062\063\142\060\060\063\066\061\141\063\071\066\061\067\067\141\071\143\142\064\061\060\146\146\066\061\146\062\060\060\061\065\141\144", 64u);
    r[9] = v_bool(v_cmp(r[7], r[8]) == 0);
    r[10] = op_req(r[9]);
    r[11] = v_str("\141\142\143\144\142\143\144\145\143\144\145\146\144\145\146\147\145\146\147\150\146\147\150\151\147\150\151\152\150\151\152\153\151\152\153\154\152\153\154\155\153\154\155\156\154\155\156\157\155\156\157\160\156\157\160\161", 56u);
    r[12] = v_bytes((const uint8_t*)(r[11]).ptr, (r[11]).len);
    r[13] = bf_n55(r[12]);
    r[14] = v_str("\062\064\070\144\066\141\066\061\144\062\060\066\063\070\142\070\145\065\143\060\062\066\071\063\060\143\063\145\066\060\063\071\141\063\063\143\145\064\065\071\066\064\146\146\062\061\066\067\146\066\145\143\145\144\144\064\061\071\144\142\060\066\143\061", 64u);
    r[15] = v_bool(v_cmp(r[13], r[14]) == 0);
    r[16] = op_req(r[15]);
    BODY_out = r[16]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n74(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[19] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((a0).i & (v_i64(6LL)).i);
    r[1] = v_bool(v_cmp(r[0], v_i64(0LL)) != 0);
    if ((r[1]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[2] = v_str("\105\137\125\116\123\125\120\120\117\122\124\105\104\137\103\105\122\124\111\106\111\103\101\124\105\123", 26u);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B9; }
BODY_B2: ;
    r[3] = v_bool(!(a3).i);
    r[4] = v_bool(((a2).i != 0) && ((r[3]).i != 0));
    r[5] = v_bool(!(a2).i);
    r[6] = v_bool(!(a4).i);
    r[7] = v_bool(((r[5]).i != 0) && ((r[6]).i != 0));
    r[8] = v_bool(((r[4]).i != 0) || ((r[7]).i != 0));
    if ((r[8]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[9] = v_str("\105\137\105\116\124\122\131\137\123\111\107\116\101\124\125\122\105", 17u);
    { ktr_val_t _t0 = r[9]; bp[0] = _t0; goto BODY_B8; }
BODY_B4: ;
    r[10] = v_i64((a0).i & (v_i64(1LL)).i);
    r[11] = v_bool(v_cmp(r[10], v_i64(0LL)) != 0);
    r[12] = v_bool(((r[11]).i != 0) || ((a1).i != 0));
    r[13] = v_bool(((a2).i != 0) && ((r[12]).i != 0));
    if ((r[13]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[14] = v_str("\105\137\120\101\122\124\111\101\114\137\117\122\137\105\106\106\105\103\124\106\125\114\137\103\117\115\120\111\114\105\122", 31u);
    { ktr_val_t _t0 = r[14]; bp[0] = _t0; goto BODY_B7; }
BODY_B6: ;
    r[15] = v_str("", 0u);
    { ktr_val_t _t0 = r[15]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[16] = bp[0];
    { ktr_val_t _t0 = r[16]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[17] = bp[0];
    { ktr_val_t _t0 = r[17]; bp[0] = _t0; goto BODY_B9; }
BODY_B9: ;
    r[18] = bp[0];
    BODY_out = r[18]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n75(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a3, a2);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[26] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i >= (a3).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_tup((const ktr_val_t[]){a4, a1, a5}, 3u);
    r[2] = v_inj(1u, r[1]);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B5; }
BODY_B2: ;
    r[3] = bf_n121(a0, a1);
    { ktr_val_t _sv = r[3]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[4] = v_inj(0u, bp[0]);
    BODY_out = r[4]; goto BODY_EXIT;
BODY_B4: ;
    r[5] = bp[0];
    r[6] = v_proj(r[5], 0u);
    r[7] = v_proj(r[5], 1u);
    r[8] = v_i64((int64_t)(r[6]).len);
    r[9] = op_wsub(r[7], r[8]);
    r[10] = bf_n2(r[9]);
    r[11] = v_str("\040\130", 2u);
    r[12] = bf_n2(a2);
    r[13] = v_str("\040\142\171\164\145\163\075", 7u);
    r[14] = bf_n2(r[8]);
    r[15] = v_str("\012", 1u);
    r[16] = op_scat(r[14], r[15]);
    r[17] = op_scat(r[13], r[16]);
    r[18] = op_scat(r[12], r[17]);
    r[19] = op_scat(r[11], r[18]);
    r[20] = op_scat(r[10], r[19]);
    r[21] = op_wadd(a2, v_i64(1LL));
    r[22] = op_lpush(a4, r[6]);
    r[23] = bf_n14(a5, r[20]);
    r[24] = bf_n75(a0, r[7], r[21], a3, r[22], r[23], fdec, 1);
    { ktr_val_t _t0 = r[24]; bp[0] = _t0; goto BODY_B5; }
BODY_B5: ;
    r[25] = bp[0];
    BODY_out = r[25]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n76(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[51] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_B22; goto BODY_B23; goto BODY_B24; goto BODY_B25; goto BODY_B26; goto BODY_B27; goto BODY_B28; goto BODY_B29; goto BODY_B30; goto BODY_B31; goto BODY_B32; goto BODY_B33; goto BODY_B34; goto BODY_B35; goto BODY_B36; goto BODY_B37; goto BODY_B38; goto BODY_B39; goto BODY_B40; goto BODY_B41; goto BODY_B42; goto BODY_B43; goto BODY_B44; goto BODY_B45; goto BODY_B46; goto BODY_B47; goto BODY_B48; goto BODY_B49; goto BODY_B50; goto BODY_B51; goto BODY_B52; goto BODY_B53; goto BODY_B54; goto BODY_B55; goto BODY_B56; goto BODY_B57; goto BODY_B58; goto BODY_B59; goto BODY_B60; goto BODY_B61; goto BODY_B62; goto BODY_B63; goto BODY_B64; goto BODY_B65; goto BODY_B66; goto BODY_B67; goto BODY_B68; goto BODY_B69; goto BODY_B70; goto BODY_B71; goto BODY_B72; goto BODY_B73; goto BODY_B74; goto BODY_B75; goto BODY_B76; goto BODY_B77; goto BODY_B78; goto BODY_B79; goto BODY_B80; goto BODY_B81; goto BODY_B82; goto BODY_B83; goto BODY_B84; goto BODY_B85; goto BODY_B86; goto BODY_B87; goto BODY_B88; goto BODY_B89; goto BODY_B90; goto BODY_B91; goto BODY_B92; goto BODY_B93; goto BODY_B94; goto BODY_B95; goto BODY_B96; goto BODY_B97; goto BODY_B98; goto BODY_B99; goto BODY_B100; goto BODY_B101; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool(v_cmp(a0, v_i64(113LL)) == 0);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B101; }
BODY_B2: ;
    r[1] = v_bool(v_cmp(a0, v_i64(114LL)) == 0);
    if ((r[1]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B101; }
BODY_B4: ;
    r[2] = v_bool(v_cmp(a0, v_i64(3LL)) == 0);
    if ((r[2]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B101; }
BODY_B6: ;
    r[3] = v_bool(v_cmp(a0, v_i64(21LL)) == 0);
    if ((r[3]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B101; }
BODY_B8: ;
    r[4] = v_bool(v_cmp(a0, v_i64(38LL)) == 0);
    if ((r[4]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B101; }
BODY_B10: ;
    r[5] = v_bool(v_cmp(a0, v_i64(64LL)) == 0);
    if ((r[5]).i != 0)
    { goto BODY_B11; }
    else
    { goto BODY_B12; }
BODY_B11: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B101; }
BODY_B12: ;
    r[6] = v_bool(v_cmp(a0, v_i64(65LL)) == 0);
    if ((r[6]).i != 0)
    { goto BODY_B13; }
    else
    { goto BODY_B14; }
BODY_B13: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B101; }
BODY_B14: ;
    r[7] = v_bool(v_cmp(a0, v_i64(71LL)) == 0);
    if ((r[7]).i != 0)
    { goto BODY_B15; }
    else
    { goto BODY_B16; }
BODY_B15: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B101; }
BODY_B16: ;
    r[8] = v_bool(v_cmp(a0, v_i64(72LL)) == 0);
    if ((r[8]).i != 0)
    { goto BODY_B17; }
    else
    { goto BODY_B18; }
BODY_B17: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B101; }
BODY_B18: ;
    r[9] = v_bool(v_cmp(a0, v_i64(82LL)) == 0);
    if ((r[9]).i != 0)
    { goto BODY_B19; }
    else
    { goto BODY_B20; }
BODY_B19: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B101; }
BODY_B20: ;
    r[10] = v_bool(v_cmp(a0, v_i64(87LL)) == 0);
    if ((r[10]).i != 0)
    { goto BODY_B21; }
    else
    { goto BODY_B22; }
BODY_B21: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B101; }
BODY_B22: ;
    r[11] = v_bool(v_cmp(a0, v_i64(91LL)) == 0);
    if ((r[11]).i != 0)
    { goto BODY_B23; }
    else
    { goto BODY_B24; }
BODY_B23: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B101; }
BODY_B24: ;
    r[12] = v_bool(v_cmp(a0, v_i64(112LL)) == 0);
    if ((r[12]).i != 0)
    { goto BODY_B25; }
    else
    { goto BODY_B26; }
BODY_B25: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B101; }
BODY_B26: ;
    r[13] = v_bool(v_cmp(a0, v_i64(115LL)) == 0);
    if ((r[13]).i != 0)
    { goto BODY_B27; }
    else
    { goto BODY_B28; }
BODY_B27: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B101; }
BODY_B28: ;
    r[14] = v_bool(v_cmp(a0, v_i64(120LL)) == 0);
    if ((r[14]).i != 0)
    { goto BODY_B29; }
    else
    { goto BODY_B30; }
BODY_B29: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B101; }
BODY_B30: ;
    r[15] = v_bool(v_cmp(a0, v_i64(16LL)) == 0);
    if ((r[15]).i != 0)
    { goto BODY_B31; }
    else
    { goto BODY_B32; }
BODY_B31: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B32: ;
    r[16] = v_bool(v_cmp(a0, v_i64(17LL)) == 0);
    if ((r[16]).i != 0)
    { goto BODY_B33; }
    else
    { goto BODY_B34; }
BODY_B33: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B34: ;
    r[17] = v_bool(v_cmp(a0, v_i64(18LL)) == 0);
    if ((r[17]).i != 0)
    { goto BODY_B35; }
    else
    { goto BODY_B36; }
BODY_B35: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B36: ;
    r[18] = v_bool(v_cmp(a0, v_i64(19LL)) == 0);
    if ((r[18]).i != 0)
    { goto BODY_B37; }
    else
    { goto BODY_B38; }
BODY_B37: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B38: ;
    r[19] = v_bool(v_cmp(a0, v_i64(20LL)) == 0);
    if ((r[19]).i != 0)
    { goto BODY_B39; }
    else
    { goto BODY_B40; }
BODY_B39: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B40: ;
    r[20] = v_bool(v_cmp(a0, v_i64(22LL)) == 0);
    if ((r[20]).i != 0)
    { goto BODY_B41; }
    else
    { goto BODY_B42; }
BODY_B41: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B42: ;
    r[21] = v_bool(v_cmp(a0, v_i64(23LL)) == 0);
    if ((r[21]).i != 0)
    { goto BODY_B43; }
    else
    { goto BODY_B44; }
BODY_B43: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B44: ;
    r[22] = v_bool(v_cmp(a0, v_i64(24LL)) == 0);
    if ((r[22]).i != 0)
    { goto BODY_B45; }
    else
    { goto BODY_B46; }
BODY_B45: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B46: ;
    r[23] = v_bool(v_cmp(a0, v_i64(25LL)) == 0);
    if ((r[23]).i != 0)
    { goto BODY_B47; }
    else
    { goto BODY_B48; }
BODY_B47: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B48: ;
    r[24] = v_bool(v_cmp(a0, v_i64(26LL)) == 0);
    if ((r[24]).i != 0)
    { goto BODY_B49; }
    else
    { goto BODY_B50; }
BODY_B49: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B50: ;
    r[25] = v_bool(v_cmp(a0, v_i64(27LL)) == 0);
    if ((r[25]).i != 0)
    { goto BODY_B51; }
    else
    { goto BODY_B52; }
BODY_B51: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B52: ;
    r[26] = v_bool(v_cmp(a0, v_i64(28LL)) == 0);
    if ((r[26]).i != 0)
    { goto BODY_B53; }
    else
    { goto BODY_B54; }
BODY_B53: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B54: ;
    r[27] = v_bool(v_cmp(a0, v_i64(29LL)) == 0);
    if ((r[27]).i != 0)
    { goto BODY_B55; }
    else
    { goto BODY_B56; }
BODY_B55: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B56: ;
    r[28] = v_bool(v_cmp(a0, v_i64(30LL)) == 0);
    if ((r[28]).i != 0)
    { goto BODY_B57; }
    else
    { goto BODY_B58; }
BODY_B57: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B58: ;
    r[29] = v_bool(v_cmp(a0, v_i64(32LL)) == 0);
    if ((r[29]).i != 0)
    { goto BODY_B59; }
    else
    { goto BODY_B60; }
BODY_B59: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B60: ;
    r[30] = v_bool(v_cmp(a0, v_i64(33LL)) == 0);
    if ((r[30]).i != 0)
    { goto BODY_B61; }
    else
    { goto BODY_B62; }
BODY_B61: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B62: ;
    r[31] = v_bool(v_cmp(a0, v_i64(34LL)) == 0);
    if ((r[31]).i != 0)
    { goto BODY_B63; }
    else
    { goto BODY_B64; }
BODY_B63: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B64: ;
    r[32] = v_bool(v_cmp(a0, v_i64(35LL)) == 0);
    if ((r[32]).i != 0)
    { goto BODY_B65; }
    else
    { goto BODY_B66; }
BODY_B65: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B66: ;
    r[33] = v_bool(v_cmp(a0, v_i64(36LL)) == 0);
    if ((r[33]).i != 0)
    { goto BODY_B67; }
    else
    { goto BODY_B68; }
BODY_B67: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B68: ;
    r[34] = v_bool(v_cmp(a0, v_i64(37LL)) == 0);
    if ((r[34]).i != 0)
    { goto BODY_B69; }
    else
    { goto BODY_B70; }
BODY_B69: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B70: ;
    r[35] = v_bool(v_cmp(a0, v_i64(39LL)) == 0);
    if ((r[35]).i != 0)
    { goto BODY_B71; }
    else
    { goto BODY_B72; }
BODY_B71: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B72: ;
    r[36] = v_bool(v_cmp(a0, v_i64(40LL)) == 0);
    if ((r[36]).i != 0)
    { goto BODY_B73; }
    else
    { goto BODY_B74; }
BODY_B73: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B74: ;
    r[37] = v_bool(v_cmp(a0, v_i64(66LL)) == 0);
    if ((r[37]).i != 0)
    { goto BODY_B75; }
    else
    { goto BODY_B76; }
BODY_B75: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B76: ;
    r[38] = v_bool(v_cmp(a0, v_i64(67LL)) == 0);
    if ((r[38]).i != 0)
    { goto BODY_B77; }
    else
    { goto BODY_B78; }
BODY_B77: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B78: ;
    r[39] = v_bool(v_cmp(a0, v_i64(70LL)) == 0);
    if ((r[39]).i != 0)
    { goto BODY_B79; }
    else
    { goto BODY_B80; }
BODY_B79: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B80: ;
    r[40] = v_bool(v_cmp(a0, v_i64(83LL)) == 0);
    if ((r[40]).i != 0)
    { goto BODY_B81; }
    else
    { goto BODY_B82; }
BODY_B81: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B82: ;
    r[41] = v_bool(v_cmp(a0, v_i64(84LL)) == 0);
    if ((r[41]).i != 0)
    { goto BODY_B83; }
    else
    { goto BODY_B84; }
BODY_B83: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B84: ;
    r[42] = v_bool(v_cmp(a0, v_i64(88LL)) == 0);
    if ((r[42]).i != 0)
    { goto BODY_B85; }
    else
    { goto BODY_B86; }
BODY_B85: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B86: ;
    r[43] = v_bool(v_cmp(a0, v_i64(90LL)) == 0);
    if ((r[43]).i != 0)
    { goto BODY_B87; }
    else
    { goto BODY_B88; }
BODY_B87: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B88: ;
    r[44] = v_bool(v_cmp(a0, v_i64(116LL)) == 0);
    if ((r[44]).i != 0)
    { goto BODY_B89; }
    else
    { goto BODY_B90; }
BODY_B89: ;
    { ktr_val_t _t0 = v_i64(2LL); bp[0] = _t0; goto BODY_B101; }
BODY_B90: ;
    r[45] = v_bool(v_cmp(a0, v_i64(41LL)) == 0);
    if ((r[45]).i != 0)
    { goto BODY_B91; }
    else
    { goto BODY_B92; }
BODY_B91: ;
    { ktr_val_t _t0 = v_i64(3LL); bp[0] = _t0; goto BODY_B101; }
BODY_B92: ;
    r[46] = v_bool(v_cmp(a0, v_i64(68LL)) == 0);
    if ((r[46]).i != 0)
    { goto BODY_B93; }
    else
    { goto BODY_B94; }
BODY_B93: ;
    { ktr_val_t _t0 = v_i64(3LL); bp[0] = _t0; goto BODY_B101; }
BODY_B94: ;
    r[47] = v_bool(v_cmp(a0, v_i64(69LL)) == 0);
    if ((r[47]).i != 0)
    { goto BODY_B95; }
    else
    { goto BODY_B96; }
BODY_B95: ;
    { ktr_val_t _t0 = v_i64(3LL); bp[0] = _t0; goto BODY_B101; }
BODY_B96: ;
    r[48] = v_bool(v_cmp(a0, v_i64(85LL)) == 0);
    if ((r[48]).i != 0)
    { goto BODY_B97; }
    else
    { goto BODY_B98; }
BODY_B97: ;
    { ktr_val_t _t0 = v_i64(3LL); bp[0] = _t0; goto BODY_B101; }
BODY_B98: ;
    r[49] = v_bool(v_cmp(a0, v_i64(89LL)) == 0);
    if ((r[49]).i != 0)
    { goto BODY_B99; }
    else
    { goto BODY_B100; }
BODY_B99: ;
    { ktr_val_t _t0 = v_i64(3LL); bp[0] = _t0; goto BODY_B101; }
BODY_B100: ;
    { ktr_val_t _t0 = v_i64(-1LL); bp[0] = _t0; goto BODY_B101; }
BODY_B101: ;
    r[50] = bp[0];
    BODY_out = r[50]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n77(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[6] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n82(a0, v_i64(17LL));
    r[1] = bf_n82(a0, v_i64(19LL));
    r[2] = v_i64((a0).i & (v_i64(4294967295LL)).i);
    r[3] = op_ushr(r[2], v_i64(10LL));
    r[4] = v_i64((r[1]).i ^ (r[3]).i);
    r[5] = v_i64((r[0]).i ^ (r[4]).i);
    BODY_out = r[5]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n78(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, v_i64(0LL));
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[12] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i <= (v_i64(0LL)).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_tup((const ktr_val_t[]){a4, a1}, 2u);
    r[2] = v_inj(1u, r[1]);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B5; }
BODY_B2: ;
    r[3] = bf_n24(a0, a1, a3);
    { ktr_val_t _sv = r[3]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[4] = v_inj(0u, bp[0]);
    BODY_out = r[4]; goto BODY_EXIT;
BODY_B4: ;
    r[5] = bp[0];
    r[6] = v_proj(r[5], 1u);
    r[7] = op_wsub(a2, v_i64(1LL));
    r[8] = v_proj(r[5], 0u);
    r[9] = op_lpush(a4, r[8]);
    r[10] = bf_n78(a0, r[6], r[7], a3, r[9], fdec, 1);
    { ktr_val_t _t0 = r[10]; bp[0] = _t0; goto BODY_B5; }
BODY_B5: ;
    r[11] = bp[0];
    BODY_out = r[11]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n79(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[45] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((int64_t)(a0).len);
    r[1] = bf_n141(a0, v_i64(0LL), r[0], 0LL, 0);
    r[2] = v_bool((r[1]).i >= (r[0]).i);
    r[3] = bf_n106(a0, r[1]);
    r[4] = v_bool(v_cmp(r[3], v_i64(123LL)) != 0);
    r[5] = v_bool(((r[2]).i != 0) || ((r[4]).i != 0));
    if ((r[5]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[6] = v_str("\145\170\160\145\143\164\145\144\040\112\123\117\116\040\157\142\152\145\143\164\040\151\156\040\162\165\156\056\152\163\157\156", 32u);
    r[7] = v_inj(0u, r[6]);
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B11; }
BODY_B2: ;
    r[8] = v_str("", 0u);
    r[9] = v_str("", 0u);
    r[10] = v_str("", 0u);
    r[11] = v_tup((const ktr_val_t[]){v_i64(0LL), r[8], r[9], r[10], v_i64(0LL), v_i64(0LL), v_bool(0)}, 7u);
    r[12] = op_wadd(r[1], v_i64(1LL));
    r[13] = v_map(NULL, 0u);
    r[14] = bf_n128(a0, r[12], r[0], r[13], r[11], 0LL, 0);
    { ktr_val_t _sv = r[14]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[15] = v_inj(0u, bp[0]);
    BODY_out = r[15]; goto BODY_EXIT;
BODY_B4: ;
    r[16] = bp[0];
    r[17] = v_proj(r[16], 0u);
    r[18] = v_proj(r[16], 1u);
    r[19] = bf_n141(a0, r[18], r[0], 0LL, 0);
    r[20] = v_bool(v_cmp(r[19], r[0]) != 0);
    if ((r[20]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[21] = v_str("\164\162\141\151\154\151\156\147\040\143\150\141\162\141\143\164\145\162\163\040\151\156\040\162\165\156\056\152\163\157\156", 31u);
    r[22] = v_inj(0u, r[21]);
    { ktr_val_t _t0 = r[22]; bp[0] = _t0; goto BODY_B10; }
BODY_B6: ;
    r[23] = v_proj(r[17], 0u);
    r[24] = v_proj(r[17], 5u);
    r[25] = v_proj(r[17], 1u);
    r[26] = v_proj(r[17], 2u);
    r[27] = v_proj(r[17], 3u);
    r[28] = v_proj(r[17], 4u);
    r[29] = v_proj(r[17], 6u);
    r[30] = bf_n95(r[23], r[25], r[26], r[27], r[28], r[24], r[29]);
    r[31] = v_bool(v_cmp(r[23], v_i64(1LL)) != 0);
    r[32] = v_bool(v_cmp(r[24], v_i64(0LL)) == 0);
    r[33] = v_bool(((r[31]).i != 0) || ((r[32]).i != 0));
    r[34] = bf_n35(v_i64(4096LL), r[24]);
    r[35] = v_bool(((r[33]).i != 0) || ((r[34]).i != 0));
    r[36] = v_bytes((const uint8_t*)(r[30]).ptr, (r[30]).len);
    r[37] = v_bool(v_cmp(a0, r[36]) != 0);
    r[38] = v_bool(((r[35]).i != 0) || ((r[37]).i != 0));
    if ((r[38]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    r[39] = v_str("\142\141\144\040\162\165\156\040\163\160\145\143\151\146\151\143\141\164\151\157\156", 21u);
    r[40] = v_inj(0u, r[39]);
    { ktr_val_t _t0 = r[40]; bp[0] = _t0; goto BODY_B9; }
BODY_B8: ;
    r[41] = v_inj(1u, r[17]);
    { ktr_val_t _t0 = r[41]; bp[0] = _t0; goto BODY_B9; }
BODY_B9: ;
    r[42] = bp[0];
    { ktr_val_t _t0 = r[42]; bp[0] = _t0; goto BODY_B10; }
BODY_B10: ;
    r[43] = bp[0];
    { ktr_val_t _t0 = r[43]; bp[0] = _t0; goto BODY_B11; }
BODY_B11: ;
    r[44] = bp[0];
    BODY_out = r[44]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n80(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((a0).i & (v_i64(4294967295LL)).i);
    BODY_out = r[0]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n81(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[14] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n104(a0, a1);
    { ktr_val_t _sv = r[0]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B1; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B2; }
    default: ktr_fault(); } }
BODY_B1: ;
    r[1] = v_inj(0u, bp[0]);
    BODY_out = r[1]; goto BODY_EXIT;
BODY_B2: ;
    r[2] = bp[0];
    r[3] = v_proj(r[2], 0u);
    r[4] = v_proj(r[2], 1u);
    r[5] = v_bool((r[3]).i <= (v_i64(1000000LL)).i);
    r[6] = v_i64((int64_t)(a0).len);
    r[7] = op_wsub(r[6], r[4]);
    r[8] = v_bool((r[3]).i <= (r[7]).i);
    r[9] = v_bool(((r[5]).i != 0) && ((r[8]).i != 0));
    if ((r[9]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[10] = v_inj(1u, r[2]);
    { ktr_val_t _t0 = r[10]; bp[0] = _t0; goto BODY_B5; }
BODY_B4: ;
    r[11] = v_str("\151\156\166\141\154\151\144\040\143\157\165\156\164", 13u);
    r[12] = v_inj(0u, r[11]);
    { ktr_val_t _t0 = r[12]; bp[0] = _t0; goto BODY_B5; }
BODY_B5: ;
    r[13] = bp[0];
    BODY_out = r[13]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n82(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[6] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((a0).i & (v_i64(4294967295LL)).i);
    r[1] = op_ushr(r[0], a1);
    r[2] = op_wsub(v_i64(32LL), a1);
    r[3] = op_shl(r[0], r[2]);
    r[4] = v_i64((r[1]).i | (r[3]).i);
    r[5] = v_i64((r[4]).i & (v_i64(4294967295LL)).i);
    BODY_out = r[5]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n83(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[24] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool(v_cmp(a2, v_i64(0LL)) == 0);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = bf_n56(a0, a1);
    { ktr_val_t _sv = r[1]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B2: ;
    r[2] = v_bool(v_cmp(a2, v_i64(1LL)) == 0);
    if ((r[2]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B3: ;
    r[3] = v_inj(0u, bp[0]);
    BODY_out = r[3]; goto BODY_EXIT;
BODY_B4: ;
    r[4] = bp[0];
    r[5] = v_proj(r[4], 0u);
    r[6] = v_proj(r[4], 1u);
    r[7] = v_tup((const ktr_val_t[]){v_i64(0LL), r[5], r[6]}, 3u);
    r[8] = v_inj(1u, r[7]);
    { ktr_val_t _t0 = r[8]; bp[0] = _t0; goto BODY_B11; }
BODY_B5: ;
    r[9] = v_bytes((const uint8_t*)"", 0u);
    r[10] = v_tup((const ktr_val_t[]){v_i64(0LL), r[9], a1}, 3u);
    r[11] = v_inj(1u, r[10]);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B11; }
BODY_B6: ;
    r[12] = v_bool(v_cmp(a2, v_i64(2LL)) == 0);
    if ((r[12]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    r[13] = bf_n104(a0, a1);
    { ktr_val_t _sv = r[13]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B9; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B10; }
    default: ktr_fault(); } }
BODY_B8: ;
    r[14] = v_str("\151\156\166\141\154\151\144\040\143\141\154\154", 12u);
    r[15] = v_inj(0u, r[14]);
    { ktr_val_t _t0 = r[15]; bp[0] = _t0; goto BODY_B11; }
BODY_B9: ;
    r[16] = v_inj(0u, bp[0]);
    BODY_out = r[16]; goto BODY_EXIT;
BODY_B10: ;
    r[17] = bp[0];
    r[18] = v_proj(r[17], 0u);
    r[19] = v_bytes((const uint8_t*)"", 0u);
    r[20] = v_proj(r[17], 1u);
    r[21] = v_tup((const ktr_val_t[]){r[18], r[19], r[20]}, 3u);
    r[22] = v_inj(1u, r[21]);
    { ktr_val_t _t0 = r[22]; bp[0] = _t0; goto BODY_B11; }
BODY_B11: ;
    r[23] = bp[0];
    BODY_out = r[23]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n84(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[11] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n141(a0, a1, a2, 0LL, 0);
    r[1] = v_bool((r[0]).i >= (a2).i);
    r[2] = bf_n106(a0, r[0]);
    r[3] = v_bool(v_cmp(r[2], v_i64(34LL)) != 0);
    r[4] = v_bool(((r[1]).i != 0) || ((r[3]).i != 0));
    if ((r[4]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[5] = v_str("\145\170\160\145\143\164\145\144\040\112\123\117\116\040\163\164\162\151\156\147", 20u);
    r[6] = v_inj(0u, r[5]);
    { ktr_val_t _t0 = r[6]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[7] = op_wadd(r[0], v_i64(1LL));
    r[8] = bf_n118();
    r[9] = bf_n120(a0, r[7], a2, r[8], 0LL, 0);
    { ktr_val_t _t0 = r[9]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[10] = bp[0];
    BODY_out = r[10]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n85(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[60] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_B22; goto BODY_B23; goto BODY_B24; goto BODY_B25; goto BODY_B26; goto BODY_B27; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n21(a0, a1);
    { ktr_val_t _sv = r[0]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B1; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B2; }
    default: ktr_fault(); } }
BODY_B1: ;
    r[1] = v_inj(0u, bp[0]);
    BODY_out = r[1]; goto BODY_EXIT;
BODY_B2: ;
    r[2] = bp[0];
    r[3] = v_proj(r[2], 0u);
    r[4] = v_proj(r[2], 1u);
    r[5] = v_bool(v_cmp(r[3], v_i64(0LL)) == 0);
    if ((r[5]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[6] = v_tup((const ktr_val_t[]){v_i64(0LL), v_i64(0LL)}, 2u);
    r[7] = v_tup((const ktr_val_t[]){r[6], r[4]}, 2u);
    r[8] = v_inj(1u, r[7]);
    { ktr_val_t _t0 = r[8]; bp[0] = _t0; goto BODY_B27; }
BODY_B4: ;
    r[9] = v_bool(v_cmp(r[3], v_i64(1LL)) == 0);
    if ((r[9]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[10] = v_tup((const ktr_val_t[]){v_i64(1LL), v_i64(0LL)}, 2u);
    r[11] = v_tup((const ktr_val_t[]){r[10], r[4]}, 2u);
    r[12] = v_inj(1u, r[11]);
    { ktr_val_t _t0 = r[12]; bp[0] = _t0; goto BODY_B27; }
BODY_B6: ;
    r[13] = v_bool(v_cmp(r[3], v_i64(2LL)) == 0);
    if ((r[13]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    r[14] = v_tup((const ktr_val_t[]){v_i64(2LL), v_i64(0LL)}, 2u);
    r[15] = v_tup((const ktr_val_t[]){r[14], r[4]}, 2u);
    r[16] = v_inj(1u, r[15]);
    { ktr_val_t _t0 = r[16]; bp[0] = _t0; goto BODY_B27; }
BODY_B8: ;
    r[17] = v_bool(v_cmp(r[3], v_i64(3LL)) == 0);
    if ((r[17]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    r[18] = bf_n144(a0, r[4]);
    { ktr_val_t _sv = r[18]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B11; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B12; }
    default: ktr_fault(); } }
BODY_B10: ;
    r[19] = v_bool(v_cmp(r[3], v_i64(4LL)) == 0);
    if ((r[19]).i != 0)
    { goto BODY_B13; }
    else
    { goto BODY_B14; }
BODY_B11: ;
    r[20] = v_inj(0u, bp[0]);
    BODY_out = r[20]; goto BODY_EXIT;
BODY_B12: ;
    r[21] = bp[0];
    r[22] = v_proj(r[21], 0u);
    r[23] = v_tup((const ktr_val_t[]){v_i64(3LL), r[22]}, 2u);
    r[24] = v_proj(r[21], 1u);
    r[25] = v_tup((const ktr_val_t[]){r[23], r[24]}, 2u);
    r[26] = v_inj(1u, r[25]);
    { ktr_val_t _t0 = r[26]; bp[0] = _t0; goto BODY_B27; }
BODY_B13: ;
    r[27] = bf_n104(a0, r[4]);
    { ktr_val_t _sv = r[27]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B15; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B16; }
    default: ktr_fault(); } }
BODY_B14: ;
    r[28] = v_bool(v_cmp(r[3], v_i64(5LL)) == 0);
    if ((r[28]).i != 0)
    { goto BODY_B17; }
    else
    { goto BODY_B18; }
BODY_B15: ;
    r[29] = v_inj(0u, bp[0]);
    BODY_out = r[29]; goto BODY_EXIT;
BODY_B16: ;
    r[30] = bp[0];
    r[31] = v_proj(r[30], 0u);
    r[32] = v_tup((const ktr_val_t[]){v_i64(4LL), r[31]}, 2u);
    r[33] = v_proj(r[30], 1u);
    r[34] = v_tup((const ktr_val_t[]){r[32], r[33]}, 2u);
    r[35] = v_inj(1u, r[34]);
    { ktr_val_t _t0 = r[35]; bp[0] = _t0; goto BODY_B27; }
BODY_B17: ;
    r[36] = v_tup((const ktr_val_t[]){v_i64(5LL), v_i64(0LL)}, 2u);
    r[37] = v_tup((const ktr_val_t[]){r[36], r[4]}, 2u);
    r[38] = v_inj(1u, r[37]);
    { ktr_val_t _t0 = r[38]; bp[0] = _t0; goto BODY_B27; }
BODY_B18: ;
    r[39] = v_bool(v_cmp(r[3], v_i64(6LL)) == 0);
    if ((r[39]).i != 0)
    { goto BODY_B19; }
    else
    { goto BODY_B20; }
BODY_B19: ;
    r[40] = bf_n104(a0, r[4]);
    { ktr_val_t _sv = r[40]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B21; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B22; }
    default: ktr_fault(); } }
BODY_B20: ;
    r[41] = v_bool(v_cmp(r[3], v_i64(7LL)) == 0);
    if ((r[41]).i != 0)
    { goto BODY_B23; }
    else
    { goto BODY_B24; }
BODY_B21: ;
    r[42] = v_inj(0u, bp[0]);
    BODY_out = r[42]; goto BODY_EXIT;
BODY_B22: ;
    r[43] = bp[0];
    r[44] = v_proj(r[43], 0u);
    r[45] = v_tup((const ktr_val_t[]){v_i64(6LL), r[44]}, 2u);
    r[46] = v_proj(r[43], 1u);
    r[47] = v_tup((const ktr_val_t[]){r[45], r[46]}, 2u);
    r[48] = v_inj(1u, r[47]);
    { ktr_val_t _t0 = r[48]; bp[0] = _t0; goto BODY_B27; }
BODY_B23: ;
    r[49] = bf_n104(a0, r[4]);
    { ktr_val_t _sv = r[49]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B25; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B26; }
    default: ktr_fault(); } }
BODY_B24: ;
    r[50] = v_str("\151\156\166\141\154\151\144\040\157\160\145\162\141\156\144", 15u);
    r[51] = v_inj(0u, r[50]);
    { ktr_val_t _t0 = r[51]; bp[0] = _t0; goto BODY_B27; }
BODY_B25: ;
    r[52] = v_inj(0u, bp[0]);
    BODY_out = r[52]; goto BODY_EXIT;
BODY_B26: ;
    r[53] = bp[0];
    r[54] = v_proj(r[53], 0u);
    r[55] = v_tup((const ktr_val_t[]){v_i64(7LL), r[54]}, 2u);
    r[56] = v_proj(r[53], 1u);
    r[57] = v_tup((const ktr_val_t[]){r[55], r[56]}, 2u);
    r[58] = v_inj(1u, r[57]);
    { ktr_val_t _t0 = r[58]; bp[0] = _t0; goto BODY_B27; }
BODY_B27: ;
    r[59] = bp[0];
    BODY_out = r[59]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n86(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a4, v_i64(0LL));
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[26] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a4).i <= (v_i64(0LL)).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = a3; bp[0] = _t0; goto BODY_B15; }
BODY_B2: ;
    r[1] = v_i64((int64_t)(a2).len);
    r[2] = v_bool(v_cmp(r[1], v_i64(0LL)) == 0);
    if ((r[2]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    { ktr_val_t _t0 = a3; bp[0] = _t0; goto BODY_B14; }
BODY_B4: ;
    r[3] = op_wsub(r[1], v_i64(1LL));
    r[4] = op_lget(a2, r[3]);
    { ktr_val_t _sv = r[4]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B5: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[5] = bp[0];
    r[6] = bf_n92(a2, r[1]);
    r[7] = v_bool(v_cmp(r[5], a1) != 0);
    r[8] = op_mget(a3, r[5]);
    { ktr_val_t _sv = r[8]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B7; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B8; }
    default: ktr_fault(); } }
BODY_B7: ;
    { ktr_val_t _t0 = v_bool(0); bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[9] = bp[0];
    r[10] = v_bool(!(r[9]).i);
    r[11] = v_bool(((r[7]).i != 0) && ((r[10]).i != 0));
    if ((r[11]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    r[12] = op_mput(a3, r[5], v_bool(1));
    r[13] = op_lget(a0, r[5]);
    { ktr_val_t _sv = r[13]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B11; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B12; }
    default: ktr_fault(); } }
BODY_B10: ;
    r[14] = op_wsub(a4, v_i64(1LL));
    r[15] = bf_n86(a0, a1, r[6], a3, r[14], fdec, 1);
    { ktr_val_t _t0 = r[15]; bp[0] = _t0; goto BODY_B13; }
BODY_B11: ;
    r[16] = bf_n123();
    { ktr_val_t _t0 = r[16]; bp[0] = _t0; goto BODY_B12; }
BODY_B12: ;
    r[17] = bp[0];
    r[18] = v_proj(r[17], 11u);
    r[19] = v_i64((int64_t)(r[18]).len);
    r[20] = bf_n115(r[18], v_i64(0LL), r[19], r[6], 0LL, 0);
    r[21] = op_wsub(a4, v_i64(1LL));
    r[22] = bf_n86(a0, a1, r[20], r[12], r[21], fdec, 1);
    { ktr_val_t _t0 = r[22]; bp[0] = _t0; goto BODY_B13; }
BODY_B13: ;
    r[23] = bp[0];
    { ktr_val_t _t0 = r[23]; bp[0] = _t0; goto BODY_B14; }
BODY_B14: ;
    r[24] = bp[0];
    { ktr_val_t _t0 = r[24]; bp[0] = _t0; goto BODY_B15; }
BODY_B15: ;
    r[25] = bp[0];
    BODY_out = r[25]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n87(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[10] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((int64_t)(a0).len);
    r[1] = op_wadd(r[0], v_i64(9LL));
    r[2] = v_i64((r[1]).i & (v_i64(63LL)).i);
    r[3] = v_bool(v_cmp(r[2], v_i64(0LL)) == 0);
    if ((r[3]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[4] = op_wsub(v_i64(64LL), r[2]);
    { ktr_val_t _t0 = r[4]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[5] = bp[0];
    r[6] = op_wadd(r[0], v_i64(9LL));
    r[7] = op_wadd(r[6], r[5]);
    r[8] = bf_n142();
    r[9] = bf_n130(a0, r[0], r[7], v_i64(0LL), r[8], 0LL, 0);
    BODY_out = r[9]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n88(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[10] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool(v_cmp(a0, v_i64(0LL)) == 0);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_str("\162\145\164", 3u);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B9; }
BODY_B2: ;
    r[2] = v_bool(v_cmp(a0, v_i64(1LL)) == 0);
    if ((r[2]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[3] = v_str("\152\155\160", 3u);
    { ktr_val_t _t0 = r[3]; bp[0] = _t0; goto BODY_B9; }
BODY_B4: ;
    r[4] = v_bool(v_cmp(a0, v_i64(2LL)) == 0);
    if ((r[4]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[5] = v_str("\142\162", 2u);
    { ktr_val_t _t0 = r[5]; bp[0] = _t0; goto BODY_B9; }
BODY_B6: ;
    r[6] = v_bool(v_cmp(a0, v_i64(3LL)) == 0);
    if ((r[6]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    r[7] = v_str("\155\141\164\143\150", 5u);
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B9; }
BODY_B8: ;
    r[8] = v_str("\164\162\141\160", 4u);
    { ktr_val_t _t0 = r[8]; bp[0] = _t0; goto BODY_B9; }
BODY_B9: ;
    r[9] = bp[0];
    BODY_out = r[9]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n89(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(v_i64(64LL), a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[31] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i >= (v_i64(64LL)).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_tup((const ktr_val_t[]){a2, a3, a4, a5}, 4u);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B5; }
BODY_B2: ;
    r[2] = bf_n5(a2);
    r[3] = bf_n80(a2);
    r[4] = bf_n5(a3);
    r[5] = bf_n80(a3);
    r[6] = bf_n5(a4);
    r[7] = bf_n80(a4);
    r[8] = bf_n5(a5);
    r[9] = bf_n80(a5);
    r[10] = op_lget(a0, a1);
    { ktr_val_t _sv = r[10]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B4; }
BODY_B4: ;
    r[11] = bp[0];
    r[12] = bf_n71(a1);
    r[13] = bf_n102(r[6]);
    r[14] = bf_n48(r[9], r[13]);
    r[15] = bf_n46(r[6], r[7], r[8]);
    r[16] = bf_n48(r[12], r[11]);
    r[17] = bf_n48(r[15], r[16]);
    r[18] = bf_n48(r[14], r[17]);
    r[19] = bf_n44(r[2]);
    r[20] = bf_n33(r[2], r[3], r[4]);
    r[21] = bf_n48(r[19], r[20]);
    r[22] = bf_n48(r[18], r[21]);
    r[23] = bf_n48(r[5], r[18]);
    r[24] = op_wadd(a1, v_i64(1LL));
    r[25] = bf_n117(r[22], r[2]);
    r[26] = bf_n117(r[3], r[4]);
    r[27] = bf_n117(r[23], r[6]);
    r[28] = bf_n117(r[7], r[8]);
    r[29] = bf_n89(a0, r[24], r[25], r[26], r[27], r[28], fdec, 1);
    { ktr_val_t _t0 = r[29]; bp[0] = _t0; goto BODY_B5; }
BODY_B5: ;
    r[30] = bp[0];
    BODY_out = r[30]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n90(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[8] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bytes((const uint8_t*)"\000\001\002\003\004\005\006\007\010\011\012\013\014\015\016\017\020\021\022\023\024\025\026\027\030\031\032\033\034\035\036\037\040\041\042\043\044\045\046\047\050\051\052\053\054\055\056\057\060\061\062\063\064\065\066\067\070\071\072\073\074\075\076\077\100\101\102\103\104\105\106\107\110\111\112\113\114\115\116\117\120\121\122\123\124\125\126\127\130\131\132\133\134\135\136\137\140\141\142\143\144\145\146\147\150\151\152\153\154\155\156\157\160\161\162\163\164\165\166\167\170\171\172\173\174\175\176\177\200\201\202\203\204\205\206\207\210\211\212\213\214\215\216\217\220\221\222\223\224\225\226\227\230\231\232\233\234\235\236\237\240\241\242\243\244\245\246\247\250\251\252\253\254\255\256\257\260\261\262\263\264\265\266\267\270\271\272\273\274\275\276\277\300\301\302\303\304\305\306\307\310\311\312\313\314\315\316\317\320\321\322\323\324\325\326\327\330\331\332\333\334\335\336\337\340\341\342\343\344\345\346\347\350\351\352\353\354\355\356\357\360\361\362\363\364\365\366\367\370\371\372\373\374\375\376\377", 256u);
    r[1] = v_i64((a0).i & (v_i64(255LL)).i);
    r[2] = op_wadd(r[1], v_i64(1LL));
    r[3] = op_bslice(r[0], r[1], r[2]);
    { ktr_val_t _sv = r[3]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B1; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B2; }
    default: ktr_fault(); } }
BODY_B1: ;
    r[4] = bp[0];
    r[5] = v_bytes((const uint8_t*)"", 0u);
    { ktr_val_t _t0 = r[5]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[6] = bp[0];
    { ktr_val_t _t0 = r[6]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[7] = bp[0];
    BODY_out = r[7]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n91(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[23] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n5(a0);
    r[1] = bf_n145(r[0]);
    r[2] = bf_n80(a0);
    r[3] = bf_n145(r[2]);
    r[4] = op_bcat(r[1], r[3]);
    r[5] = bf_n5(a1);
    r[6] = bf_n145(r[5]);
    r[7] = bf_n80(a1);
    r[8] = bf_n145(r[7]);
    r[9] = op_bcat(r[6], r[8]);
    r[10] = op_bcat(r[4], r[9]);
    r[11] = bf_n5(a2);
    r[12] = bf_n145(r[11]);
    r[13] = bf_n80(a2);
    r[14] = bf_n145(r[13]);
    r[15] = op_bcat(r[12], r[14]);
    r[16] = bf_n5(a3);
    r[17] = bf_n145(r[16]);
    r[18] = bf_n80(a3);
    r[19] = bf_n145(r[18]);
    r[20] = op_bcat(r[17], r[19]);
    r[21] = op_bcat(r[15], r[20]);
    r[22] = op_bcat(r[10], r[21]);
    BODY_out = r[22]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n92(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[6] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i <= (v_i64(0LL)).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_list(NULL, 0u);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[2] = op_wsub(a1, v_i64(1LL));
    r[3] = v_list(NULL, 0u);
    r[4] = bf_n101(a0, v_i64(0LL), r[2], r[3], 0LL, 0);
    { ktr_val_t _t0 = r[4]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[5] = bp[0];
    BODY_out = r[5]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n93(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[23] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n5(a0);
    r[1] = bf_n116(r[0]);
    r[2] = bf_n80(a0);
    r[3] = bf_n116(r[2]);
    r[4] = op_scat(r[1], r[3]);
    r[5] = bf_n5(a1);
    r[6] = bf_n116(r[5]);
    r[7] = bf_n80(a1);
    r[8] = bf_n116(r[7]);
    r[9] = op_scat(r[6], r[8]);
    r[10] = op_scat(r[4], r[9]);
    r[11] = bf_n5(a2);
    r[12] = bf_n116(r[11]);
    r[13] = bf_n80(a2);
    r[14] = bf_n116(r[13]);
    r[15] = op_scat(r[12], r[14]);
    r[16] = bf_n5(a3);
    r[17] = bf_n116(r[16]);
    r[18] = bf_n80(a3);
    r[19] = bf_n116(r[18]);
    r[20] = op_scat(r[17], r[19]);
    r[21] = op_scat(r[15], r[20]);
    r[22] = op_scat(r[10], r[21]);
    BODY_out = r[22]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n94(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[2] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((int64_t)(a0).len);
    r[1] = bf_n11(a0, v_i64(0LL), r[0], 0LL, 0);
    BODY_out = r[1]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n95(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[31] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_str("\173\012\040\040\042\166\145\162\163\151\157\156\042\072\040", 15u);
    r[1] = bf_n10(a0);
    r[2] = v_str("\054\012\040\040\042\145\156\164\162\171\042\072\040", 13u);
    r[3] = bf_n98(a1);
    r[4] = v_str("\054\012\040\040\042\151\156\160\165\164\042\072\040", 13u);
    r[5] = bf_n98(a2);
    r[6] = v_str("\054\012\040\040\042\143\157\155\160\151\154\145\162\042\072\040", 16u);
    r[7] = bf_n98(a3);
    r[8] = v_str("\054\012\040\040\042\155\141\170\137\163\164\145\160\163\042\072\040", 17u);
    r[9] = bf_n10(a4);
    r[10] = v_str("\054\012\040\040\042\155\141\170\137\144\145\160\164\150\042\072\040", 17u);
    r[11] = bf_n10(a5);
    r[12] = v_str("\054\012\040\040\042\143\157\155\160\162\145\163\163\042\072\040", 16u);
    if ((a6).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[13] = v_str("\164\162\165\145", 4u);
    { ktr_val_t _t0 = r[13]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[14] = v_str("\146\141\154\163\145", 5u);
    { ktr_val_t _t0 = r[14]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[15] = bp[0];
    r[16] = v_str("\012\175", 2u);
    r[17] = op_scat(r[15], r[16]);
    r[18] = op_scat(r[12], r[17]);
    r[19] = op_scat(r[11], r[18]);
    r[20] = op_scat(r[10], r[19]);
    r[21] = op_scat(r[9], r[20]);
    r[22] = op_scat(r[8], r[21]);
    r[23] = op_scat(r[7], r[22]);
    r[24] = op_scat(r[6], r[23]);
    r[25] = op_scat(r[5], r[24]);
    r[26] = op_scat(r[4], r[25]);
    r[27] = op_scat(r[3], r[26]);
    r[28] = op_scat(r[2], r[27]);
    r[29] = op_scat(r[1], r[28]);
    r[30] = op_scat(r[0], r[29]);
    BODY_out = r[30]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n96(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[20] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i >= (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = a5; bp[0] = _t0; goto BODY_B13; }
BODY_B2: ;
    r[1] = op_mget(a4, a1);
    { ktr_val_t _sv = r[1]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    { ktr_val_t _t0 = v_bool(0); bp[0] = _t0; goto BODY_B4; }
BODY_B4: ;
    r[2] = bp[0];
    r[3] = v_bool(!(r[2]).i);
    if ((r[3]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[4] = op_lget(a0, a1);
    { ktr_val_t _sv = r[4]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B7; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B8; }
    default: ktr_fault(); } }
BODY_B6: ;
    r[5] = op_wadd(a1, v_i64(1LL));
    r[6] = bf_n96(a0, r[5], a2, a3, a4, a5, fdec, 1);
    { ktr_val_t _t0 = r[6]; bp[0] = _t0; goto BODY_B12; }
BODY_B7: ;
    r[7] = bf_n123();
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[8] = bp[0];
    r[9] = v_proj(r[8], 11u);
    r[10] = v_i64((int64_t)(r[9]).len);
    r[11] = bf_n34(r[9], v_i64(0LL), r[10], a3, 0LL, 0);
    if ((r[11]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    r[12] = op_wadd(a1, v_i64(1LL));
    r[13] = op_lpush(a5, a1);
    r[14] = bf_n96(a0, r[12], a2, a3, a4, r[13], fdec, 1);
    { ktr_val_t _t0 = r[14]; bp[0] = _t0; goto BODY_B11; }
BODY_B10: ;
    r[15] = op_wadd(a1, v_i64(1LL));
    r[16] = bf_n96(a0, r[15], a2, a3, a4, a5, fdec, 1);
    { ktr_val_t _t0 = r[16]; bp[0] = _t0; goto BODY_B11; }
BODY_B11: ;
    r[17] = bp[0];
    { ktr_val_t _t0 = r[17]; bp[0] = _t0; goto BODY_B12; }
BODY_B12: ;
    r[18] = bp[0];
    { ktr_val_t _t0 = r[18]; bp[0] = _t0; goto BODY_B13; }
BODY_B13: ;
    r[19] = bp[0];
    BODY_out = r[19]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n97(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, v_i64(0LL));
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[12] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i <= (v_i64(0LL)).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_tup((const ktr_val_t[]){a3, a1}, 2u);
    r[2] = v_inj(1u, r[1]);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B5; }
BODY_B2: ;
    r[3] = bf_n56(a0, a1);
    { ktr_val_t _sv = r[3]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[4] = v_inj(0u, bp[0]);
    BODY_out = r[4]; goto BODY_EXIT;
BODY_B4: ;
    r[5] = bp[0];
    r[6] = v_proj(r[5], 1u);
    r[7] = op_wsub(a2, v_i64(1LL));
    r[8] = v_proj(r[5], 0u);
    r[9] = op_lpush(a3, r[8]);
    r[10] = bf_n97(a0, r[6], r[7], r[9], fdec, 1);
    { ktr_val_t _t0 = r[10]; bp[0] = _t0; goto BODY_B5; }
BODY_B5: ;
    r[11] = bp[0];
    BODY_out = r[11]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n98(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[15] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bytes((const uint8_t*)(a0).ptr, (a0).len);
    r[1] = v_i64((int64_t)(r[0]).len);
    r[2] = bf_n51(r[0], v_i64(0LL), r[1], 0LL, 0);
    if ((r[2]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[3] = v_str("\042", 1u);
    r[4] = v_str("\042", 1u);
    r[5] = op_scat(a0, r[4]);
    r[6] = op_scat(r[3], r[5]);
    { ktr_val_t _t0 = r[6]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[7] = bf_n118();
    r[8] = v_str("\042", 1u);
    r[9] = bf_n14(r[7], r[8]);
    r[10] = bf_n23(a0, r[0], v_i64(0LL), r[1], r[9], 0LL, 0);
    r[11] = v_str("\042", 1u);
    r[12] = bf_n14(r[10], r[11]);
    r[13] = bf_n37(r[12]);
    { ktr_val_t _t0 = r[13]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[14] = bp[0];
    BODY_out = r[14]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n99(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[9] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((int64_t)(a0).len);
    r[1] = v_i64((int64_t)(a1).len);
    r[2] = v_bool((r[0]).i < (r[1]).i);
    if ((r[2]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = r[0]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[3] = bp[0];
    r[4] = bf_n47(a0, a1, v_i64(0LL), r[3], 0LL, 0);
    r[5] = v_bool(v_cmp(r[4], v_i64(0LL)) != 0);
    if ((r[5]).i != 0)
    { goto BODY_B4; }
    else
    { goto BODY_B5; }
BODY_B4: ;
    r[6] = v_bool((r[4]).i < (v_i64(0LL)).i);
    { ktr_val_t _t0 = r[6]; bp[0] = _t0; goto BODY_B6; }
BODY_B5: ;
    r[7] = v_bool((r[0]).i < (r[1]).i);
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[8] = bp[0];
    BODY_out = r[8]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n100(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[7] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    if ((a0).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[0] = v_str("\123\157\155\145\050", 5u);
    r[1] = bf_n143(a1);
    r[2] = v_str("\051", 1u);
    r[3] = op_scat(r[1], r[2]);
    r[4] = op_scat(r[0], r[3]);
    { ktr_val_t _t0 = r[4]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[5] = v_str("\116\157\156\145", 4u);
    { ktr_val_t _t0 = r[5]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[6] = bp[0];
    BODY_out = r[6]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n101(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[7] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i >= (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = a3; bp[0] = _t0; goto BODY_B5; }
BODY_B2: ;
    r[1] = op_wadd(a1, v_i64(1LL));
    r[2] = op_lget(a0, a1);
    { ktr_val_t _sv = r[2]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B4; }
BODY_B4: ;
    r[3] = bp[0];
    r[4] = op_lpush(a3, r[3]);
    r[5] = bf_n101(a0, r[1], a2, r[4], fdec, 1);
    { ktr_val_t _t0 = r[5]; bp[0] = _t0; goto BODY_B5; }
BODY_B5: ;
    r[6] = bp[0];
    BODY_out = r[6]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n102(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[5] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n82(a0, v_i64(6LL));
    r[1] = bf_n82(a0, v_i64(11LL));
    r[2] = bf_n82(a0, v_i64(25LL));
    r[3] = v_i64((r[1]).i ^ (r[2]).i);
    r[4] = v_i64((r[0]).i ^ (r[3]).i);
    BODY_out = r[4]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n103(ktr_val_t a0, ktr_val_t a1, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(v_i64(64LL), a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[22] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i >= (v_i64(64LL)).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = a0; bp[0] = _t0; goto BODY_B11; }
BODY_B2: ;
    r[1] = op_wsub(a1, v_i64(15LL));
    r[2] = op_lget(a0, r[1]);
    { ktr_val_t _sv = r[2]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B4; }
BODY_B4: ;
    r[3] = bp[0];
    r[4] = op_wsub(a1, v_i64(2LL));
    r[5] = op_lget(a0, r[4]);
    { ktr_val_t _sv = r[5]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B5: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[6] = bp[0];
    r[7] = op_wsub(a1, v_i64(16LL));
    r[8] = op_lget(a0, r[7]);
    { ktr_val_t _sv = r[8]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B7; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B8; }
    default: ktr_fault(); } }
BODY_B7: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[9] = bp[0];
    r[10] = op_wsub(a1, v_i64(7LL));
    r[11] = op_lget(a0, r[10]);
    { ktr_val_t _sv = r[11]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B9; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B10; }
    default: ktr_fault(); } }
BODY_B9: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B10; }
BODY_B10: ;
    r[12] = bp[0];
    r[13] = bf_n77(r[6]);
    r[14] = bf_n48(r[13], r[12]);
    r[15] = bf_n30(r[3]);
    r[16] = bf_n48(r[15], r[9]);
    r[17] = bf_n48(r[14], r[16]);
    r[18] = op_lpush(a0, r[17]);
    r[19] = op_wadd(a1, v_i64(1LL));
    r[20] = bf_n103(r[18], r[19], fdec, 1);
    { ktr_val_t _t0 = r[20]; bp[0] = _t0; goto BODY_B11; }
BODY_B11: ;
    r[21] = bp[0];
    BODY_out = r[21]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n104(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n9(a0, a1, v_i64(0LL), v_i64(0LL), 0LL, 0);
    BODY_out = r[0]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n105(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[45] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool(v_cmp(a2, v_i64(0LL)) == 0);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = bf_n85(a0, a1);
    { ktr_val_t _sv = r[1]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B2: ;
    r[2] = v_bool(v_cmp(a2, v_i64(1LL)) == 0);
    if ((r[2]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B3: ;
    r[3] = v_inj(0u, bp[0]);
    BODY_out = r[3]; goto BODY_EXIT;
BODY_B4: ;
    r[4] = bp[0];
    r[5] = v_proj(r[4], 0u);
    r[6] = v_proj(r[4], 1u);
    r[7] = v_tup((const ktr_val_t[]){r[5], v_i64(0LL), r[6]}, 3u);
    r[8] = v_inj(1u, r[7]);
    { ktr_val_t _t0 = r[8]; bp[0] = _t0; goto BODY_B21; }
BODY_B5: ;
    r[9] = v_tup((const ktr_val_t[]){v_i64(0LL), v_i64(0LL)}, 2u);
    r[10] = v_tup((const ktr_val_t[]){r[9], v_i64(1LL), a1}, 3u);
    r[11] = v_inj(1u, r[10]);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B21; }
BODY_B6: ;
    r[12] = v_bool(v_cmp(a2, v_i64(2LL)) == 0);
    if ((r[12]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    r[13] = bf_n85(a0, a1);
    { ktr_val_t _sv = r[13]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B9; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B10; }
    default: ktr_fault(); } }
BODY_B8: ;
    r[14] = v_bool(v_cmp(a2, v_i64(3LL)) == 0);
    if ((r[14]).i != 0)
    { goto BODY_B11; }
    else
    { goto BODY_B12; }
BODY_B9: ;
    r[15] = v_inj(0u, bp[0]);
    BODY_out = r[15]; goto BODY_EXIT;
BODY_B10: ;
    r[16] = bp[0];
    r[17] = v_proj(r[16], 0u);
    r[18] = v_proj(r[16], 1u);
    r[19] = v_tup((const ktr_val_t[]){r[17], v_i64(2LL), r[18]}, 3u);
    r[20] = v_inj(1u, r[19]);
    { ktr_val_t _t0 = r[20]; bp[0] = _t0; goto BODY_B21; }
BODY_B11: ;
    r[21] = bf_n85(a0, a1);
    { ktr_val_t _sv = r[21]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B13; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B14; }
    default: ktr_fault(); } }
BODY_B12: ;
    r[22] = v_bool(v_cmp(a2, v_i64(4LL)) == 0);
    if ((r[22]).i != 0)
    { goto BODY_B17; }
    else
    { goto BODY_B18; }
BODY_B13: ;
    r[23] = v_inj(0u, bp[0]);
    BODY_out = r[23]; goto BODY_EXIT;
BODY_B14: ;
    r[24] = bp[0];
    r[25] = v_proj(r[24], 1u);
    r[26] = bf_n81(a0, r[25]);
    { ktr_val_t _sv = r[26]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B15; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B16; }
    default: ktr_fault(); } }
BODY_B15: ;
    r[27] = v_inj(0u, bp[0]);
    BODY_out = r[27]; goto BODY_EXIT;
BODY_B16: ;
    r[28] = bp[0];
    r[29] = v_proj(r[24], 0u);
    r[30] = v_proj(r[28], 0u);
    r[31] = v_proj(r[28], 1u);
    r[32] = v_tup((const ktr_val_t[]){r[29], r[30], r[31]}, 3u);
    r[33] = v_inj(1u, r[32]);
    { ktr_val_t _t0 = r[33]; bp[0] = _t0; goto BODY_B21; }
BODY_B17: ;
    r[34] = bf_n24(a0, a1, a3);
    { ktr_val_t _sv = r[34]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B19; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B20; }
    default: ktr_fault(); } }
BODY_B18: ;
    r[35] = v_str("\151\156\166\141\154\151\144\040\164\145\162\155\151\156\141\164\157\162", 18u);
    r[36] = v_inj(0u, r[35]);
    { ktr_val_t _t0 = r[36]; bp[0] = _t0; goto BODY_B21; }
BODY_B19: ;
    r[37] = v_inj(0u, bp[0]);
    BODY_out = r[37]; goto BODY_EXIT;
BODY_B20: ;
    r[38] = bp[0];
    r[39] = v_proj(r[38], 0u);
    r[40] = v_tup((const ktr_val_t[]){v_i64(3LL), r[39]}, 2u);
    r[41] = v_proj(r[38], 1u);
    r[42] = v_tup((const ktr_val_t[]){r[40], v_i64(0LL), r[41]}, 3u);
    r[43] = v_inj(1u, r[42]);
    { ktr_val_t _t0 = r[43]; bp[0] = _t0; goto BODY_B21; }
BODY_B21: ;
    r[44] = bp[0];
    BODY_out = r[44]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n106(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[4] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = op_bat(a0, a1);
    { ktr_val_t _sv = r[0]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B1; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B2; }
    default: ktr_fault(); } }
BODY_B1: ;
    r[1] = bp[0];
    { ktr_val_t _t0 = v_i64(-1LL); bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[2] = bp[0];
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[3] = bp[0];
    BODY_out = r[3]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n107(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7, ktr_val_t a8, ktr_val_t a9, ktr_val_t a10, ktr_val_t a11, ktr_val_t a12, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    (void)a8;
    (void)a9;
    (void)a10;
    (void)a11;
    (void)a12;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a3, a2);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[152] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_B22; goto BODY_B23; goto BODY_B24; goto BODY_B25; goto BODY_B26; goto BODY_B27; goto BODY_B28; goto BODY_B29; goto BODY_B30; goto BODY_B31; goto BODY_B32; goto BODY_B33; goto BODY_B34; goto BODY_B35; goto BODY_B36; goto BODY_B37; goto BODY_B38; goto BODY_B39; goto BODY_B40; goto BODY_B41; goto BODY_B42; goto BODY_B43; goto BODY_B44; goto BODY_B45; goto BODY_B46; goto BODY_B47; goto BODY_B48; goto BODY_B49; goto BODY_B50; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i >= (a3).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_tup((const ktr_val_t[]){a7, a8, a1, a11, a12}, 5u);
    r[2] = v_inj(1u, r[1]);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B50; }
BODY_B2: ;
    r[3] = bf_n56(a0, a1);
    { ktr_val_t _sv = r[3]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[4] = v_inj(0u, bp[0]);
    BODY_out = r[4]; goto BODY_EXIT;
BODY_B4: ;
    r[5] = bp[0];
    r[6] = v_proj(r[5], 0u);
    r[7] = v_proj(r[5], 1u);
    r[8] = bf_n134(a0, r[7]);
    { ktr_val_t _sv = r[8]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B5: ;
    r[9] = v_inj(0u, bp[0]);
    BODY_out = r[9]; goto BODY_EXIT;
BODY_B6: ;
    r[10] = bp[0];
    r[11] = v_proj(r[10], 0u);
    r[12] = v_proj(r[10], 1u);
    r[13] = op_wadd(r[12], r[11]);
    r[14] = bf_n18(a0, r[12]);
    { ktr_val_t _sv = r[14]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B7; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B8; }
    default: ktr_fault(); } }
BODY_B7: ;
    r[15] = v_inj(0u, bp[0]);
    BODY_out = r[15]; goto BODY_EXIT;
BODY_B8: ;
    r[16] = bp[0];
    r[17] = v_proj(r[16], 0u);
    r[18] = v_proj(r[16], 1u);
    r[19] = bf_n81(a0, r[18]);
    { ktr_val_t _sv = r[19]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B9; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B10; }
    default: ktr_fault(); } }
BODY_B9: ;
    r[20] = v_inj(0u, bp[0]);
    BODY_out = r[20]; goto BODY_EXIT;
BODY_B10: ;
    r[21] = bp[0];
    r[22] = v_i64((int64_t)(a4).len);
    r[23] = v_proj(r[21], 1u);
    r[24] = v_proj(r[21], 0u);
    r[25] = v_list(NULL, 0u);
    r[26] = bf_n78(a0, r[23], r[24], r[22], r[25], 0LL, 0);
    { ktr_val_t _sv = r[26]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B11; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B12; }
    default: ktr_fault(); } }
BODY_B11: ;
    r[27] = v_inj(0u, bp[0]);
    BODY_out = r[27]; goto BODY_EXIT;
BODY_B12: ;
    r[28] = bp[0];
    r[29] = v_proj(r[28], 0u);
    r[30] = v_proj(r[28], 1u);
    r[31] = bf_n24(a0, r[30], r[22]);
    { ktr_val_t _sv = r[31]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B13; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B14; }
    default: ktr_fault(); } }
BODY_B13: ;
    r[32] = v_inj(0u, bp[0]);
    BODY_out = r[32]; goto BODY_EXIT;
BODY_B14: ;
    r[33] = bp[0];
    r[34] = v_proj(r[33], 0u);
    r[35] = v_proj(r[33], 1u);
    r[36] = bf_n21(a0, r[35]);
    { ktr_val_t _sv = r[36]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B15; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B16; }
    default: ktr_fault(); } }
BODY_B15: ;
    r[37] = v_inj(0u, bp[0]);
    BODY_out = r[37]; goto BODY_EXIT;
BODY_B16: ;
    r[38] = bp[0];
    r[39] = v_proj(r[38], 0u);
    r[40] = v_i64((v_i64(-1LL)).i ^ (v_i64(63LL)).i);
    r[41] = v_i64((r[39]).i & (r[40]).i);
    r[42] = v_bool(v_cmp(r[41], v_i64(0LL)) != 0);
    if ((r[42]).i != 0)
    { goto BODY_B17; }
    else
    { goto BODY_B18; }
BODY_B17: ;
    r[43] = v_str("\165\156\153\156\157\167\156\040\145\146\146\145\143\164", 14u);
    r[44] = v_inj(0u, r[43]);
    { ktr_val_t _t0 = r[44]; bp[0] = _t0; goto BODY_B49; }
BODY_B18: ;
    r[45] = v_i64((int64_t)(r[29]).len);
    r[46] = v_list(NULL, 0u);
    r[47] = bf_n62(a4, r[29], v_i64(0LL), r[45], r[46], 0LL, 0);
    r[48] = bf_n146(a4, r[47], r[34]);
    r[49] = v_proj(r[38], 1u);
    r[50] = bf_n81(a0, r[49]);
    { ktr_val_t _sv = r[50]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B19; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B20; }
    default: ktr_fault(); } }
BODY_B19: ;
    r[51] = v_inj(0u, bp[0]);
    BODY_out = r[51]; goto BODY_EXIT;
BODY_B20: ;
    r[52] = bp[0];
    r[53] = v_proj(r[52], 1u);
    r[54] = v_proj(r[52], 0u);
    r[55] = v_list(NULL, 0u);
    r[56] = bf_n97(a0, r[53], r[54], r[55], 0LL, 0);
    { ktr_val_t _sv = r[56]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B21; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B22; }
    default: ktr_fault(); } }
BODY_B21: ;
    r[57] = v_inj(0u, bp[0]);
    BODY_out = r[57]; goto BODY_EXIT;
BODY_B22: ;
    r[58] = bp[0];
    r[59] = v_proj(r[58], 0u);
    r[60] = bf_n2(a1);
    r[61] = v_str("\040\116", 2u);
    r[62] = bf_n94(r[6]);
    r[63] = v_str("\040\164\145\163\164\075", 6u);
    if ((r[17]).i != 0)
    { goto BODY_B23; }
    else
    { goto BODY_B24; }
BODY_B23: ;
    r[64] = v_str("\164\162\165\145\040", 5u);
    { ktr_val_t _t0 = r[64]; bp[0] = _t0; goto BODY_B25; }
BODY_B24: ;
    r[65] = v_str("\146\141\154\163\145\040", 6u);
    { ktr_val_t _t0 = r[65]; bp[0] = _t0; goto BODY_B25; }
BODY_B25: ;
    r[66] = bp[0];
    r[67] = bf_n148(r[29]);
    r[68] = v_str("\040\055\076\040", 4u);
    r[69] = bf_n2(r[34]);
    r[70] = v_str("\040\145\146\146\145\143\164\163\075", 9u);
    r[71] = bf_n2(r[39]);
    r[72] = v_str("\040\123\103\103\075", 5u);
    r[73] = bf_n32(r[59]);
    r[74] = v_str("\012", 1u);
    r[75] = op_scat(r[73], r[74]);
    r[76] = op_scat(r[72], r[75]);
    r[77] = op_scat(r[71], r[76]);
    r[78] = op_scat(r[70], r[77]);
    r[79] = op_scat(r[69], r[78]);
    r[80] = op_scat(r[68], r[79]);
    r[81] = op_scat(r[67], r[80]);
    r[82] = op_scat(r[66], r[81]);
    r[83] = op_scat(r[63], r[82]);
    r[84] = op_scat(r[62], r[83]);
    r[85] = op_scat(r[61], r[84]);
    r[86] = op_scat(r[60], r[85]);
    r[87] = bf_n14(a11, r[86]);
    r[88] = v_proj(r[58], 1u);
    r[89] = v_str("\144\145\143", 3u);
    r[90] = bf_n139(a0, r[88], r[89], r[22], a5, a6, r[87], a12);
    { ktr_val_t _sv = r[90]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B26; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B27; }
    default: ktr_fault(); } }
BODY_B26: ;
    r[91] = v_inj(0u, bp[0]);
    BODY_out = r[91]; goto BODY_EXIT;
BODY_B27: ;
    r[92] = bp[0];
    r[93] = v_proj(r[92], 1u);
    r[94] = v_str("\160\162\145", 3u);
    r[95] = v_proj(r[92], 2u);
    r[96] = v_proj(r[92], 3u);
    r[97] = bf_n139(a0, r[93], r[94], r[22], a5, a6, r[95], r[96]);
    { ktr_val_t _sv = r[97]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B28; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B29; }
    default: ktr_fault(); } }
BODY_B28: ;
    r[98] = v_inj(0u, bp[0]);
    BODY_out = r[98]; goto BODY_EXIT;
BODY_B29: ;
    r[99] = bp[0];
    r[100] = v_proj(r[99], 1u);
    r[101] = v_str("\160\157\163\164", 4u);
    r[102] = v_proj(r[99], 2u);
    r[103] = v_proj(r[99], 3u);
    r[104] = bf_n139(a0, r[100], r[101], r[22], a5, a6, r[102], r[103]);
    { ktr_val_t _sv = r[104]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B30; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B31; }
    default: ktr_fault(); } }
BODY_B30: ;
    r[105] = v_inj(0u, bp[0]);
    BODY_out = r[105]; goto BODY_EXIT;
BODY_B31: ;
    r[106] = bp[0];
    r[107] = v_proj(r[106], 1u);
    r[108] = v_str("\142\157\144\171", 4u);
    r[109] = v_proj(r[106], 2u);
    r[110] = v_proj(r[106], 3u);
    r[111] = bf_n139(a0, r[107], r[108], r[22], a5, a6, r[109], r[110]);
    { ktr_val_t _sv = r[111]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B32; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B33; }
    default: ktr_fault(); } }
BODY_B32: ;
    r[112] = v_inj(0u, bp[0]);
    BODY_out = r[112]; goto BODY_EXIT;
BODY_B33: ;
    r[113] = bp[0];
    r[114] = v_proj(r[113], 1u);
    r[115] = bf_n18(a0, r[114]);
    { ktr_val_t _sv = r[115]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B34; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B35; }
    default: ktr_fault(); } }
BODY_B34: ;
    r[116] = v_inj(0u, bp[0]);
    BODY_out = r[116]; goto BODY_EXIT;
BODY_B35: ;
    r[117] = bp[0];
    r[118] = v_proj(r[117], 0u);
    r[119] = v_bool(!(r[118]).i);
    if ((r[119]).i != 0)
    { goto BODY_B36; }
    else
    { goto BODY_B37; }
BODY_B36: ;
    r[120] = v_proj(r[117], 1u);
    { ktr_val_t _t0 = r[120]; bp[0] = _t0; goto BODY_B42; }
BODY_B37: ;
    r[121] = v_proj(r[117], 1u);
    r[122] = bf_n68(a0, r[121], v_i64(2LL), 0LL, 0);
    { ktr_val_t _sv = r[122]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B38; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B39; }
    default: ktr_fault(); } }
BODY_B38: ;
    r[123] = v_inj(0u, bp[0]);
    BODY_out = r[123]; goto BODY_EXIT;
BODY_B39: ;
    r[124] = bp[0];
    r[125] = bf_n53(a0, r[124], v_i64(2LL), a5, a6, 0LL, 0);
    { ktr_val_t _sv = r[125]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B40; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B41; }
    default: ktr_fault(); } }
BODY_B40: ;
    r[126] = v_inj(0u, bp[0]);
    BODY_out = r[126]; goto BODY_EXIT;
BODY_B41: ;
    r[127] = bp[0];
    { ktr_val_t _t0 = r[127]; bp[0] = _t0; goto BODY_B42; }
BODY_B42: ;
    r[128] = bp[0];
    r[129] = v_bool(v_cmp(r[128], r[13]) != 0);
    if ((r[129]).i != 0)
    { goto BODY_B43; }
    else
    { goto BODY_B44; }
BODY_B43: ;
    r[130] = v_str("\156\157\144\145\040\142\157\144\171\040\154\145\156\147\164\150", 16u);
    r[131] = v_inj(0u, r[130]);
    { ktr_val_t _t0 = r[131]; bp[0] = _t0; goto BODY_B48; }
BODY_B44: ;
    r[132] = bf_n99(a9, r[6]);
    r[133] = v_bool(!(r[132]).i);
    r[134] = v_bool(((a10).i != 0) && ((r[133]).i != 0));
    if ((r[134]).i != 0)
    { goto BODY_B45; }
    else
    { goto BODY_B46; }
BODY_B45: ;
    r[135] = v_str("\165\156\163\157\162\164\145\144\040\156\157\144\145\040\111\104\163", 17u);
    r[136] = v_inj(0u, r[135]);
    { ktr_val_t _t0 = r[136]; bp[0] = _t0; goto BODY_B47; }
BODY_B46: ;
    r[137] = v_proj(r[92], 0u);
    r[138] = v_proj(r[99], 0u);
    r[139] = v_proj(r[106], 0u);
    r[140] = v_proj(r[113], 0u);
    r[141] = v_tup((const ktr_val_t[]){r[6], r[47], r[48], r[39], r[59], r[137], r[138], r[139], r[140], a1, r[17]}, 11u);
    r[142] = op_wadd(a2, v_i64(1LL));
    r[143] = op_lpush(a7, r[141]);
    r[144] = op_mput(a8, r[6], a1);
    r[145] = v_proj(r[113], 2u);
    r[146] = v_proj(r[113], 3u);
    r[147] = bf_n107(a0, r[128], r[142], a3, a4, a5, a6, r[143], r[144], r[6], v_bool(1), r[145], r[146], fdec, 1);
    { ktr_val_t _t0 = r[147]; bp[0] = _t0; goto BODY_B47; }
BODY_B47: ;
    r[148] = bp[0];
    { ktr_val_t _t0 = r[148]; bp[0] = _t0; goto BODY_B48; }
BODY_B48: ;
    r[149] = bp[0];
    { ktr_val_t _t0 = r[149]; bp[0] = _t0; goto BODY_B49; }
BODY_B49: ;
    r[150] = bp[0];
    { ktr_val_t _t0 = r[150]; bp[0] = _t0; goto BODY_B50; }
BODY_B50: ;
    r[151] = bp[0];
    BODY_out = r[151]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n108(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(v_i64(10LL), a2);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[49] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_B22; goto BODY_B23; goto BODY_B24; goto BODY_B25; goto BODY_B26; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i >= (v_i64(10LL)).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_str("\142\141\144\040\123\114\105\102", 8u);
    r[2] = v_inj(0u, r[1]);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B26; }
BODY_B2: ;
    r[3] = bf_n21(a0, a1);
    { ktr_val_t _sv = r[3]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[4] = v_inj(0u, bp[0]);
    BODY_out = r[4]; goto BODY_EXIT;
BODY_B4: ;
    r[5] = bp[0];
    r[6] = v_proj(r[5], 0u);
    r[7] = v_proj(r[5], 1u);
    r[8] = v_bool(v_cmp(a2, v_i64(9LL)) == 0);
    if ((r[8]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[9] = v_bool((r[6]).i >= (v_i64(128LL)).i);
    if ((r[9]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B6: ;
    r[10] = op_wmul(v_i64(7LL), a2);
    r[11] = v_i64((r[6]).i & (v_i64(127LL)).i);
    r[12] = op_shl(r[11], r[10]);
    r[13] = v_i64((a3).i | (r[12]).i);
    r[14] = v_bool((r[6]).i < (v_i64(128LL)).i);
    if ((r[14]).i != 0)
    { goto BODY_B16; }
    else
    { goto BODY_B17; }
BODY_B7: ;
    r[15] = v_str("\142\141\144\040\123\114\105\102", 8u);
    r[16] = v_inj(0u, r[15]);
    { ktr_val_t _t0 = r[16]; bp[0] = _t0; goto BODY_B15; }
BODY_B8: ;
    r[17] = v_bool(v_cmp(r[6], v_i64(0LL)) == 0);
    if ((r[17]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    r[18] = v_tup((const ktr_val_t[]){a3, r[7]}, 2u);
    r[19] = v_inj(1u, r[18]);
    { ktr_val_t _t0 = r[19]; bp[0] = _t0; goto BODY_B14; }
BODY_B10: ;
    r[20] = v_bool(v_cmp(r[6], v_i64(127LL)) == 0);
    if ((r[20]).i != 0)
    { goto BODY_B11; }
    else
    { goto BODY_B12; }
BODY_B11: ;
    r[21] = op_shl(v_i64(1LL), v_i64(63LL));
    r[22] = v_i64((a3).i | (r[21]).i);
    r[23] = v_tup((const ktr_val_t[]){r[22], r[7]}, 2u);
    r[24] = v_inj(1u, r[23]);
    { ktr_val_t _t0 = r[24]; bp[0] = _t0; goto BODY_B13; }
BODY_B12: ;
    r[25] = v_str("\123\114\105\102\040\157\166\145\162\146\154\157\167", 13u);
    r[26] = v_inj(0u, r[25]);
    { ktr_val_t _t0 = r[26]; bp[0] = _t0; goto BODY_B13; }
BODY_B13: ;
    r[27] = bp[0];
    { ktr_val_t _t0 = r[27]; bp[0] = _t0; goto BODY_B14; }
BODY_B14: ;
    r[28] = bp[0];
    { ktr_val_t _t0 = r[28]; bp[0] = _t0; goto BODY_B15; }
BODY_B15: ;
    r[29] = bp[0];
    { ktr_val_t _t0 = r[29]; bp[0] = _t0; goto BODY_B25; }
BODY_B16: ;
    r[30] = v_i64((r[6]).i & (v_i64(64LL)).i);
    r[31] = v_bool(v_cmp(r[30], v_i64(0LL)) != 0);
    if ((r[31]).i != 0)
    { goto BODY_B18; }
    else
    { goto BODY_B19; }
BODY_B17: ;
    r[32] = op_wadd(a2, v_i64(1LL));
    r[33] = bf_n108(a0, r[7], r[32], r[13], fdec, 1);
    { ktr_val_t _t0 = r[33]; bp[0] = _t0; goto BODY_B24; }
BODY_B18: ;
    r[34] = v_bool(v_cmp(a2, v_i64(8LL)) == 0);
    if ((r[34]).i != 0)
    { goto BODY_B20; }
    else
    { goto BODY_B21; }
BODY_B19: ;
    r[35] = v_tup((const ktr_val_t[]){r[13], r[7]}, 2u);
    r[36] = v_inj(1u, r[35]);
    { ktr_val_t _t0 = r[36]; bp[0] = _t0; goto BODY_B23; }
BODY_B20: ;
    r[37] = op_shl(v_i64(1LL), v_i64(63LL));
    r[38] = v_i64((r[13]).i | (r[37]).i);
    { ktr_val_t _t0 = r[38]; bp[0] = _t0; goto BODY_B22; }
BODY_B21: ;
    r[39] = op_wadd(r[10], v_i64(7LL));
    r[40] = op_shl(v_i64(1LL), r[39]);
    r[41] = op_wsub(r[13], r[40]);
    { ktr_val_t _t0 = r[41]; bp[0] = _t0; goto BODY_B22; }
BODY_B22: ;
    r[42] = bp[0];
    r[43] = v_tup((const ktr_val_t[]){r[42], r[7]}, 2u);
    r[44] = v_inj(1u, r[43]);
    { ktr_val_t _t0 = r[44]; bp[0] = _t0; goto BODY_B23; }
BODY_B23: ;
    r[45] = bp[0];
    { ktr_val_t _t0 = r[45]; bp[0] = _t0; goto BODY_B24; }
BODY_B24: ;
    r[46] = bp[0];
    { ktr_val_t _t0 = r[46]; bp[0] = _t0; goto BODY_B25; }
BODY_B25: ;
    r[47] = bp[0];
    { ktr_val_t _t0 = r[47]; bp[0] = _t0; goto BODY_B26; }
BODY_B26: ;
    r[48] = bp[0];
    BODY_out = r[48]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n109(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[32] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i >= (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = a4; bp[0] = _t0; goto BODY_B8; }
BODY_B2: ;
    r[1] = op_lget(a0, a1);
    { ktr_val_t _sv = r[1]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[2] = bf_n123();
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B4; }
BODY_B4: ;
    r[3] = bp[0];
    r[4] = v_proj(r[3], 2u);
    r[5] = v_bool(!(r[4]).i);
    if ((r[5]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[6] = op_wadd(a1, v_i64(1LL));
    r[7] = op_lpush(a4, r[3]);
    r[8] = bf_n109(a0, r[6], a2, a3, r[7], fdec, 1);
    { ktr_val_t _t0 = r[8]; bp[0] = _t0; goto BODY_B7; }
BODY_B6: ;
    r[9] = v_list((const ktr_val_t[]){v_i64(0LL)}, 1u);
    r[10] = v_map(NULL, 0u);
    r[11] = bf_n86(a0, a1, r[9], r[10], a3, 0LL, 0);
    r[12] = v_list(NULL, 0u);
    r[13] = bf_n96(a0, v_i64(0LL), a2, a1, r[11], r[12], 0LL, 0);
    r[14] = v_proj(r[3], 0u);
    r[15] = v_proj(r[3], 1u);
    r[16] = v_proj(r[3], 2u);
    r[17] = v_proj(r[3], 3u);
    r[18] = v_proj(r[3], 4u);
    r[19] = v_proj(r[3], 5u);
    r[20] = v_proj(r[3], 6u);
    r[21] = v_proj(r[3], 7u);
    r[22] = v_proj(r[3], 8u);
    r[23] = v_proj(r[3], 9u);
    r[24] = v_proj(r[3], 10u);
    r[25] = v_proj(r[3], 11u);
    r[26] = v_tup((const ktr_val_t[]){r[14], r[15], r[16], r[17], r[18], r[19], r[20], r[21], r[22], r[23], r[24], r[25], r[13]}, 13u);
    r[27] = op_wadd(a1, v_i64(1LL));
    r[28] = op_lpush(a4, r[26]);
    r[29] = bf_n109(a0, r[27], a2, a3, r[28], fdec, 1);
    { ktr_val_t _t0 = r[29]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[30] = bp[0];
    { ktr_val_t _t0 = r[30]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[31] = bp[0];
    BODY_out = r[31]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n110(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[3] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_str("\122\105\112\105\103\124\040", 7u);
    r[1] = bf_n25(a0);
    r[2] = op_scat(r[0], r[1]);
    BODY_out = r[2]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n111(ktr_val_t a0, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = v_i64((a0).i & (v_i64(2147483647LL)).i);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[8] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((a0).i & (v_i64(2147483647LL)).i);
    r[1] = v_bool((r[0]).i < (v_i64(16LL)).i);
    if ((r[1]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[2] = bf_n63(r[0]);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[3] = op_ushr(r[0], v_i64(4LL));
    r[4] = bf_n111(r[3], fdec, 1);
    r[5] = bf_n63(r[0]);
    r[6] = op_scat(r[4], r[5]);
    { ktr_val_t _t0 = r[6]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[7] = bp[0];
    BODY_out = r[7]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n112(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[22] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i >= (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_str("", 0u);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B8; }
BODY_B2: ;
    r[2] = op_wadd(a1, v_i64(1LL));
    r[3] = v_bool(v_cmp(r[2], a2) == 0);
    if ((r[3]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[4] = v_str("\042", 1u);
    r[5] = op_lget(a0, a1);
    { ktr_val_t _sv = r[5]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B4: ;
    r[6] = op_wsub(a2, a1);
    r[7] = op_ushr(r[6], v_i64(1LL));
    r[8] = op_wadd(a1, r[7]);
    r[9] = bf_n112(a0, a1, r[8], fdec, 1);
    r[10] = v_str("\054\040", 2u);
    r[11] = bf_n112(a0, r[8], a2, fdec, 1);
    r[12] = op_scat(r[10], r[11]);
    r[13] = op_scat(r[9], r[12]);
    { ktr_val_t _t0 = r[13]; bp[0] = _t0; goto BODY_B7; }
BODY_B5: ;
    r[14] = v_bytes((const uint8_t*)"", 0u);
    { ktr_val_t _t0 = r[14]; bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[15] = bp[0];
    r[16] = bf_n94(r[15]);
    r[17] = v_str("\042", 1u);
    r[18] = op_scat(r[16], r[17]);
    r[19] = op_scat(r[4], r[18]);
    { ktr_val_t _t0 = r[19]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[20] = bp[0];
    { ktr_val_t _t0 = r[20]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[21] = bp[0];
    BODY_out = r[21]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n113(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[33] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((int64_t)(a0).len);
    r[1] = bf_n141(a0, v_i64(0LL), r[0], 0LL, 0);
    r[2] = v_bool((r[1]).i >= (r[0]).i);
    r[3] = bf_n106(a0, r[1]);
    r[4] = v_bool(v_cmp(r[3], v_i64(91LL)) != 0);
    r[5] = v_bool(((r[2]).i != 0) || ((r[4]).i != 0));
    if ((r[5]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[6] = v_str("\145\170\160\145\143\164\145\144\040\112\123\117\116\040\141\162\162\141\171\040\157\146\040\151\156\164\145\147\145\162\163", 31u);
    r[7] = v_inj(0u, r[6]);
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B14; }
BODY_B2: ;
    r[8] = op_wadd(r[1], v_i64(1LL));
    r[9] = bf_n141(a0, r[8], r[0], 0LL, 0);
    r[10] = v_bool((r[9]).i >= (r[0]).i);
    if ((r[10]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[11] = v_str("\165\156\164\145\162\155\151\156\141\164\145\144\040\112\123\117\116\040\141\162\162\141\171", 23u);
    r[12] = v_inj(0u, r[11]);
    { ktr_val_t _t0 = r[12]; bp[0] = _t0; goto BODY_B13; }
BODY_B4: ;
    r[13] = bf_n106(a0, r[9]);
    r[14] = v_bool(v_cmp(r[13], v_i64(93LL)) == 0);
    if ((r[14]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[15] = v_list(NULL, 0u);
    r[16] = op_wadd(r[9], v_i64(1LL));
    r[17] = v_tup((const ktr_val_t[]){r[15], r[16]}, 2u);
    { ktr_val_t _t0 = r[17]; bp[0] = _t0; goto BODY_B9; }
BODY_B6: ;
    r[18] = v_list(NULL, 0u);
    r[19] = bf_n127(a0, r[9], r[0], r[18], 0LL, 0);
    { ktr_val_t _sv = r[19]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B7; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B8; }
    default: ktr_fault(); } }
BODY_B7: ;
    r[20] = v_inj(0u, bp[0]);
    BODY_out = r[20]; goto BODY_EXIT;
BODY_B8: ;
    r[21] = bp[0];
    { ktr_val_t _t0 = r[21]; bp[0] = _t0; goto BODY_B9; }
BODY_B9: ;
    r[22] = bp[0];
    r[23] = v_proj(r[22], 1u);
    r[24] = bf_n141(a0, r[23], r[0], 0LL, 0);
    r[25] = v_bool(v_cmp(r[24], r[0]) != 0);
    if ((r[25]).i != 0)
    { goto BODY_B10; }
    else
    { goto BODY_B11; }
BODY_B10: ;
    r[26] = v_str("\164\162\141\151\154\151\156\147\040\143\150\141\162\141\143\164\145\162\163\040\151\156\040\112\123\117\116\040\151\156\160\165\164", 33u);
    r[27] = v_inj(0u, r[26]);
    { ktr_val_t _t0 = r[27]; bp[0] = _t0; goto BODY_B12; }
BODY_B11: ;
    r[28] = v_proj(r[22], 0u);
    r[29] = v_inj(1u, r[28]);
    { ktr_val_t _t0 = r[29]; bp[0] = _t0; goto BODY_B12; }
BODY_B12: ;
    r[30] = bp[0];
    { ktr_val_t _t0 = r[30]; bp[0] = _t0; goto BODY_B13; }
BODY_B13: ;
    r[31] = bp[0];
    { ktr_val_t _t0 = r[31]; bp[0] = _t0; goto BODY_B14; }
BODY_B14: ;
    r[32] = bp[0];
    BODY_out = r[32]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n114(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a3, a2);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[51] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_B22; goto BODY_B23; goto BODY_B24; goto BODY_B25; goto BODY_B26; goto BODY_B27; goto BODY_B28; goto BODY_B29; goto BODY_B30; goto BODY_B31; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i >= (a3).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = a4; bp[0] = _t0; goto BODY_B31; }
BODY_B2: ;
    r[1] = bf_n147(a1, a2);
    r[2] = v_proj(r[1], 0u);
    r[3] = v_proj(r[1], 1u);
    r[4] = v_bool((r[3]).i < (v_i64(1LL)).i);
    if ((r[4]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B5; }
BODY_B4: ;
    r[5] = v_proj(r[1], 1u);
    { ktr_val_t _t0 = r[5]; bp[0] = _t0; goto BODY_B5; }
BODY_B5: ;
    r[6] = bp[0];
    r[7] = op_wadd(a2, r[6]);
    r[8] = v_bool(v_cmp(r[2], v_i64(0LL)) == 0);
    if ((r[8]).i != 0)
    { goto BODY_B6; }
    else
    { goto BODY_B7; }
BODY_B6: ;
    r[9] = v_str("\134\060", 2u);
    { ktr_val_t _t0 = r[9]; bp[0] = _t0; goto BODY_B30; }
BODY_B7: ;
    r[10] = v_bool(v_cmp(r[2], v_i64(9LL)) == 0);
    if ((r[10]).i != 0)
    { goto BODY_B8; }
    else
    { goto BODY_B9; }
BODY_B8: ;
    r[11] = v_str("\134\164", 2u);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B30; }
BODY_B9: ;
    r[12] = v_bool(v_cmp(r[2], v_i64(10LL)) == 0);
    if ((r[12]).i != 0)
    { goto BODY_B10; }
    else
    { goto BODY_B11; }
BODY_B10: ;
    r[13] = v_str("\134\156", 2u);
    { ktr_val_t _t0 = r[13]; bp[0] = _t0; goto BODY_B30; }
BODY_B11: ;
    r[14] = v_bool(v_cmp(r[2], v_i64(13LL)) == 0);
    if ((r[14]).i != 0)
    { goto BODY_B12; }
    else
    { goto BODY_B13; }
BODY_B12: ;
    r[15] = v_str("\134\162", 2u);
    { ktr_val_t _t0 = r[15]; bp[0] = _t0; goto BODY_B30; }
BODY_B13: ;
    r[16] = v_bool(v_cmp(r[2], v_i64(34LL)) == 0);
    if ((r[16]).i != 0)
    { goto BODY_B14; }
    else
    { goto BODY_B15; }
BODY_B14: ;
    r[17] = v_str("\134\042", 2u);
    { ktr_val_t _t0 = r[17]; bp[0] = _t0; goto BODY_B30; }
BODY_B15: ;
    r[18] = v_bool(v_cmp(r[2], v_i64(92LL)) == 0);
    if ((r[18]).i != 0)
    { goto BODY_B16; }
    else
    { goto BODY_B17; }
BODY_B16: ;
    r[19] = v_str("\134\134", 2u);
    { ktr_val_t _t0 = r[19]; bp[0] = _t0; goto BODY_B30; }
BODY_B17: ;
    r[20] = v_bool((r[2]).i >= (v_i64(32LL)).i);
    r[21] = v_bool((r[2]).i <= (v_i64(126LL)).i);
    r[22] = v_bool(((r[20]).i != 0) && ((r[21]).i != 0));
    if ((r[22]).i != 0)
    { goto BODY_B18; }
    else
    { goto BODY_B19; }
BODY_B18: ;
    r[23] = op_sslice(a0, a2, r[7]);
    { ktr_val_t _sv = r[23]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B20; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B21; }
    default: ktr_fault(); } }
BODY_B19: ;
    r[24] = v_bool((r[2]).i < (v_i64(32LL)).i);
    r[25] = v_bool(v_cmp(r[2], v_i64(127LL)) == 0);
    r[26] = v_bool(((r[24]).i != 0) || ((r[25]).i != 0));
    r[27] = v_bool((r[2]).i >= (v_i64(128LL)).i);
    r[28] = v_bool((r[2]).i <= (v_i64(159LL)).i);
    r[29] = v_bool(((r[27]).i != 0) && ((r[28]).i != 0));
    r[30] = v_bool(((r[26]).i != 0) || ((r[29]).i != 0));
    if ((r[30]).i != 0)
    { goto BODY_B23; }
    else
    { goto BODY_B24; }
BODY_B20: ;
    r[31] = bp[0];
    r[32] = v_str("", 0u);
    { ktr_val_t _t0 = r[32]; bp[0] = _t0; goto BODY_B22; }
BODY_B21: ;
    r[33] = bp[0];
    { ktr_val_t _t0 = r[33]; bp[0] = _t0; goto BODY_B22; }
BODY_B22: ;
    r[34] = bp[0];
    { ktr_val_t _t0 = r[34]; bp[0] = _t0; goto BODY_B29; }
BODY_B23: ;
    r[35] = v_str("\134\165\173", 3u);
    r[36] = bf_n111(r[2], 0LL, 0);
    r[37] = v_str("\175", 1u);
    r[38] = op_scat(r[36], r[37]);
    r[39] = op_scat(r[35], r[38]);
    { ktr_val_t _t0 = r[39]; bp[0] = _t0; goto BODY_B28; }
BODY_B24: ;
    r[40] = op_sslice(a0, a2, r[7]);
    { ktr_val_t _sv = r[40]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B25; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B26; }
    default: ktr_fault(); } }
BODY_B25: ;
    r[41] = bp[0];
    r[42] = v_str("", 0u);
    { ktr_val_t _t0 = r[42]; bp[0] = _t0; goto BODY_B27; }
BODY_B26: ;
    r[43] = bp[0];
    { ktr_val_t _t0 = r[43]; bp[0] = _t0; goto BODY_B27; }
BODY_B27: ;
    r[44] = bp[0];
    { ktr_val_t _t0 = r[44]; bp[0] = _t0; goto BODY_B28; }
BODY_B28: ;
    r[45] = bp[0];
    { ktr_val_t _t0 = r[45]; bp[0] = _t0; goto BODY_B29; }
BODY_B29: ;
    r[46] = bp[0];
    { ktr_val_t _t0 = r[46]; bp[0] = _t0; goto BODY_B30; }
BODY_B30: ;
    r[47] = bp[0];
    r[48] = bf_n14(a4, r[47]);
    r[49] = bf_n114(a0, a1, r[7], a3, r[48], fdec, 1);
    { ktr_val_t _t0 = r[49]; bp[0] = _t0; goto BODY_B31; }
BODY_B31: ;
    r[50] = bp[0];
    BODY_out = r[50]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n115(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[10] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i >= (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = a3; bp[0] = _t0; goto BODY_B5; }
BODY_B2: ;
    r[1] = op_lget(a0, a1);
    { ktr_val_t _sv = r[1]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[2] = v_list(NULL, 0u);
    r[3] = v_tup((const ktr_val_t[]){v_i64(0LL), r[2]}, 2u);
    { ktr_val_t _t0 = r[3]; bp[0] = _t0; goto BODY_B4; }
BODY_B4: ;
    r[4] = bp[0];
    r[5] = op_wadd(a1, v_i64(1LL));
    r[6] = v_proj(r[4], 0u);
    r[7] = op_lpush(a3, r[6]);
    r[8] = bf_n115(a0, r[5], a2, r[7], fdec, 1);
    { ktr_val_t _t0 = r[8]; bp[0] = _t0; goto BODY_B5; }
BODY_B5: ;
    r[9] = bp[0];
    BODY_out = r[9]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n116(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[10] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = op_ushr(a0, v_i64(24LL));
    r[1] = bf_n132(r[0]);
    r[2] = op_ushr(a0, v_i64(16LL));
    r[3] = bf_n132(r[2]);
    r[4] = op_scat(r[1], r[3]);
    r[5] = op_ushr(a0, v_i64(8LL));
    r[6] = bf_n132(r[5]);
    r[7] = bf_n132(a0);
    r[8] = op_scat(r[6], r[7]);
    r[9] = op_scat(r[4], r[8]);
    BODY_out = r[9]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n117(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[4] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((a0).i & (v_i64(4294967295LL)).i);
    r[1] = op_shl(r[0], v_i64(32LL));
    r[2] = v_i64((a1).i & (v_i64(4294967295LL)).i);
    r[3] = v_i64((r[1]).i | (r[2]).i);
    BODY_out = r[3]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n118(void) {
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[3] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_list(NULL, 0u);
    r[1] = v_list(NULL, 0u);
    r[2] = v_tup((const ktr_val_t[]){r[0], r[1]}, 2u);
    BODY_out = r[2]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n119(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[7] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = op_ushr(a0, v_i64(61LL));
    r[1] = v_i64((r[0]).i & (v_i64(7LL)).i);
    r[2] = v_bool(v_cmp(r[1], v_i64(0LL)) != 0);
    if ((r[2]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = v_i64(-1LL); bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[3] = op_shl(a0, v_i64(3LL));
    { ktr_val_t _t0 = r[3]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[4] = bp[0];
    r[5] = bf_n35(r[4], v_i64(500000LL));
    if ((r[5]).i != 0)
    { goto BODY_B4; }
    else
    { goto BODY_B5; }
BODY_B4: ;
    { ktr_val_t _t0 = v_i64(500000LL); bp[0] = _t0; goto BODY_B6; }
BODY_B5: ;
    { ktr_val_t _t0 = r[4]; bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[6] = bp[0];
    BODY_out = r[6]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n120(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[106] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_B22; goto BODY_B23; goto BODY_B24; goto BODY_B25; goto BODY_B26; goto BODY_B27; goto BODY_B28; goto BODY_B29; goto BODY_B30; goto BODY_B31; goto BODY_B32; goto BODY_B33; goto BODY_B34; goto BODY_B35; goto BODY_B36; goto BODY_B37; goto BODY_B38; goto BODY_B39; goto BODY_B40; goto BODY_B41; goto BODY_B42; goto BODY_B43; goto BODY_B44; goto BODY_B45; goto BODY_B46; goto BODY_B47; goto BODY_B48; goto BODY_B49; goto BODY_B50; goto BODY_B51; goto BODY_B52; goto BODY_B53; goto BODY_B54; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i >= (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_str("\165\156\164\145\162\155\151\156\141\164\145\144\040\112\123\117\116\040\163\164\162\151\156\147", 24u);
    r[2] = v_inj(0u, r[1]);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B54; }
BODY_B2: ;
    r[3] = bf_n106(a0, a1);
    r[4] = v_bool(v_cmp(r[3], v_i64(34LL)) == 0);
    if ((r[4]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[5] = bf_n37(a3);
    r[6] = op_wadd(a1, v_i64(1LL));
    r[7] = v_tup((const ktr_val_t[]){r[5], r[6]}, 2u);
    r[8] = v_inj(1u, r[7]);
    { ktr_val_t _t0 = r[8]; bp[0] = _t0; goto BODY_B53; }
BODY_B4: ;
    r[9] = v_bool((r[3]).i < (v_i64(32LL)).i);
    if ((r[9]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[10] = v_str("\165\156\145\163\143\141\160\145\144\040\143\157\156\164\162\157\154\040\143\150\141\162\141\143\164\145\162\040\151\156\040\112\123\117\116\040\163\164\162\151\156\147", 42u);
    r[11] = v_inj(0u, r[10]);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B52; }
BODY_B6: ;
    r[12] = v_bool(v_cmp(r[3], v_i64(92LL)) == 0);
    if ((r[12]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    r[13] = op_wadd(a1, v_i64(1LL));
    r[14] = v_bool((r[13]).i >= (a2).i);
    if ((r[14]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B8: ;
    r[15] = bf_n147(a0, a1);
    r[16] = v_proj(r[15], 1u);
    r[17] = v_bool((r[16]).i < (v_i64(1LL)).i);
    if ((r[17]).i != 0)
    { goto BODY_B39; }
    else
    { goto BODY_B40; }
BODY_B9: ;
    r[18] = v_str("\164\162\165\156\143\141\164\145\144\040\145\163\143\141\160\145\040\151\156\040\112\123\117\116\040\163\164\162\151\156\147", 31u);
    r[19] = v_inj(0u, r[18]);
    { ktr_val_t _t0 = r[19]; bp[0] = _t0; goto BODY_B38; }
BODY_B10: ;
    r[20] = op_wadd(a1, v_i64(1LL));
    r[21] = bf_n106(a0, r[20]);
    r[22] = v_bool(v_cmp(r[21], v_i64(34LL)) == 0);
    if ((r[22]).i != 0)
    { goto BODY_B11; }
    else
    { goto BODY_B12; }
BODY_B11: ;
    r[23] = op_wadd(a1, v_i64(2LL));
    r[24] = v_str("\042", 1u);
    r[25] = bf_n14(a3, r[24]);
    r[26] = bf_n120(a0, r[23], a2, r[25], fdec, 1);
    { ktr_val_t _t0 = r[26]; bp[0] = _t0; goto BODY_B37; }
BODY_B12: ;
    r[27] = v_bool(v_cmp(r[21], v_i64(92LL)) == 0);
    if ((r[27]).i != 0)
    { goto BODY_B13; }
    else
    { goto BODY_B14; }
BODY_B13: ;
    r[28] = op_wadd(a1, v_i64(2LL));
    r[29] = v_str("\134", 1u);
    r[30] = bf_n14(a3, r[29]);
    r[31] = bf_n120(a0, r[28], a2, r[30], fdec, 1);
    { ktr_val_t _t0 = r[31]; bp[0] = _t0; goto BODY_B37; }
BODY_B14: ;
    r[32] = v_bool(v_cmp(r[21], v_i64(47LL)) == 0);
    if ((r[32]).i != 0)
    { goto BODY_B15; }
    else
    { goto BODY_B16; }
BODY_B15: ;
    r[33] = op_wadd(a1, v_i64(2LL));
    r[34] = v_str("\057", 1u);
    r[35] = bf_n14(a3, r[34]);
    r[36] = bf_n120(a0, r[33], a2, r[35], fdec, 1);
    { ktr_val_t _t0 = r[36]; bp[0] = _t0; goto BODY_B37; }
BODY_B16: ;
    r[37] = v_bool(v_cmp(r[21], v_i64(98LL)) == 0);
    if ((r[37]).i != 0)
    { goto BODY_B17; }
    else
    { goto BODY_B18; }
BODY_B17: ;
    r[38] = bf_n0(v_i64(8LL));
    { ktr_val_t _sv = r[38]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B19; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B20; }
    default: ktr_fault(); } }
BODY_B18: ;
    r[39] = v_bool(v_cmp(r[21], v_i64(102LL)) == 0);
    if ((r[39]).i != 0)
    { goto BODY_B21; }
    else
    { goto BODY_B22; }
BODY_B19: ;
    r[40] = v_inj(0u, bp[0]);
    BODY_out = r[40]; goto BODY_EXIT;
BODY_B20: ;
    r[41] = bp[0];
    r[42] = op_wadd(a1, v_i64(2LL));
    r[43] = bf_n14(a3, r[41]);
    r[44] = bf_n120(a0, r[42], a2, r[43], fdec, 1);
    { ktr_val_t _t0 = r[44]; bp[0] = _t0; goto BODY_B37; }
BODY_B21: ;
    r[45] = bf_n0(v_i64(12LL));
    { ktr_val_t _sv = r[45]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B23; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B24; }
    default: ktr_fault(); } }
BODY_B22: ;
    r[46] = v_bool(v_cmp(r[21], v_i64(110LL)) == 0);
    if ((r[46]).i != 0)
    { goto BODY_B25; }
    else
    { goto BODY_B26; }
BODY_B23: ;
    r[47] = v_inj(0u, bp[0]);
    BODY_out = r[47]; goto BODY_EXIT;
BODY_B24: ;
    r[48] = bp[0];
    r[49] = op_wadd(a1, v_i64(2LL));
    r[50] = bf_n14(a3, r[48]);
    r[51] = bf_n120(a0, r[49], a2, r[50], fdec, 1);
    { ktr_val_t _t0 = r[51]; bp[0] = _t0; goto BODY_B37; }
BODY_B25: ;
    r[52] = op_wadd(a1, v_i64(2LL));
    r[53] = v_str("\012", 1u);
    r[54] = bf_n14(a3, r[53]);
    r[55] = bf_n120(a0, r[52], a2, r[54], fdec, 1);
    { ktr_val_t _t0 = r[55]; bp[0] = _t0; goto BODY_B37; }
BODY_B26: ;
    r[56] = v_bool(v_cmp(r[21], v_i64(114LL)) == 0);
    if ((r[56]).i != 0)
    { goto BODY_B27; }
    else
    { goto BODY_B28; }
BODY_B27: ;
    r[57] = op_wadd(a1, v_i64(2LL));
    r[58] = v_str("\015", 1u);
    r[59] = bf_n14(a3, r[58]);
    r[60] = bf_n120(a0, r[57], a2, r[59], fdec, 1);
    { ktr_val_t _t0 = r[60]; bp[0] = _t0; goto BODY_B37; }
BODY_B28: ;
    r[61] = v_bool(v_cmp(r[21], v_i64(116LL)) == 0);
    if ((r[61]).i != 0)
    { goto BODY_B29; }
    else
    { goto BODY_B30; }
BODY_B29: ;
    r[62] = op_wadd(a1, v_i64(2LL));
    r[63] = v_str("\011", 1u);
    r[64] = bf_n14(a3, r[63]);
    r[65] = bf_n120(a0, r[62], a2, r[64], fdec, 1);
    { ktr_val_t _t0 = r[65]; bp[0] = _t0; goto BODY_B37; }
BODY_B30: ;
    r[66] = v_bool(v_cmp(r[21], v_i64(117LL)) == 0);
    if ((r[66]).i != 0)
    { goto BODY_B31; }
    else
    { goto BODY_B32; }
BODY_B31: ;
    r[67] = op_wadd(a1, v_i64(2LL));
    r[68] = bf_n1(a0, r[67], a2);
    { ktr_val_t _sv = r[68]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B33; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B34; }
    default: ktr_fault(); } }
BODY_B32: ;
    r[69] = v_str("\151\156\166\141\154\151\144\040\112\123\117\116\040\145\163\143\141\160\145", 19u);
    r[70] = v_inj(0u, r[69]);
    { ktr_val_t _t0 = r[70]; bp[0] = _t0; goto BODY_B37; }
BODY_B33: ;
    r[71] = v_inj(0u, bp[0]);
    BODY_out = r[71]; goto BODY_EXIT;
BODY_B34: ;
    r[72] = bp[0];
    r[73] = bf_n0(r[72]);
    { ktr_val_t _sv = r[73]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B35; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B36; }
    default: ktr_fault(); } }
BODY_B35: ;
    r[74] = v_inj(0u, bp[0]);
    BODY_out = r[74]; goto BODY_EXIT;
BODY_B36: ;
    r[75] = bp[0];
    r[76] = op_wadd(a1, v_i64(6LL));
    r[77] = bf_n14(a3, r[75]);
    r[78] = bf_n120(a0, r[76], a2, r[77], fdec, 1);
    { ktr_val_t _t0 = r[78]; bp[0] = _t0; goto BODY_B37; }
BODY_B37: ;
    r[79] = bp[0];
    { ktr_val_t _t0 = r[79]; bp[0] = _t0; goto BODY_B38; }
BODY_B38: ;
    r[80] = bp[0];
    { ktr_val_t _t0 = r[80]; bp[0] = _t0; goto BODY_B51; }
BODY_B39: ;
    { ktr_val_t _t0 = v_i64(1LL); bp[0] = _t0; goto BODY_B41; }
BODY_B40: ;
    r[81] = v_proj(r[15], 1u);
    { ktr_val_t _t0 = r[81]; bp[0] = _t0; goto BODY_B41; }
BODY_B41: ;
    r[82] = bp[0];
    r[83] = op_wadd(a1, r[82]);
    r[84] = v_bool((r[83]).i > (a2).i);
    if ((r[84]).i != 0)
    { goto BODY_B42; }
    else
    { goto BODY_B43; }
BODY_B42: ;
    r[85] = v_str("\164\162\165\156\143\141\164\145\144\040\125\124\106\055\070\040\151\156\040\112\123\117\116\040\163\164\162\151\156\147", 30u);
    r[86] = v_inj(0u, r[85]);
    { ktr_val_t _t0 = r[86]; bp[0] = _t0; goto BODY_B50; }
BODY_B43: ;
    r[87] = op_bslice(a0, a1, r[83]);
    { ktr_val_t _sv = r[87]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B44; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B45; }
    default: ktr_fault(); } }
BODY_B44: ;
    r[88] = bp[0];
    r[89] = v_str("\142\141\144\040\163\154\151\143\145", 9u);
    r[90] = v_inj(0u, r[89]);
    { ktr_val_t _t0 = r[90]; bp[0] = _t0; goto BODY_B49; }
BODY_B45: ;
    r[91] = bp[0];
    r[92] = op_b2s(r[91]);
    { ktr_val_t _sv = r[92]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B46; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B47; }
    default: ktr_fault(); } }
BODY_B46: ;
    r[93] = bp[0];
    r[94] = v_str("\151\156\166\141\154\151\144\040\125\124\106\055\070\040\151\156\040\112\123\117\116\040\163\164\162\151\156\147", 28u);
    r[95] = v_inj(0u, r[94]);
    { ktr_val_t _t0 = r[95]; bp[0] = _t0; goto BODY_B48; }
BODY_B47: ;
    r[96] = bp[0];
    r[97] = bf_n14(a3, r[96]);
    r[98] = bf_n120(a0, r[83], a2, r[97], fdec, 1);
    { ktr_val_t _t0 = r[98]; bp[0] = _t0; goto BODY_B48; }
BODY_B48: ;
    r[99] = bp[0];
    { ktr_val_t _t0 = r[99]; bp[0] = _t0; goto BODY_B49; }
BODY_B49: ;
    r[100] = bp[0];
    { ktr_val_t _t0 = r[100]; bp[0] = _t0; goto BODY_B50; }
BODY_B50: ;
    r[101] = bp[0];
    { ktr_val_t _t0 = r[101]; bp[0] = _t0; goto BODY_B51; }
BODY_B51: ;
    r[102] = bp[0];
    { ktr_val_t _t0 = r[102]; bp[0] = _t0; goto BODY_B52; }
BODY_B52: ;
    r[103] = bp[0];
    { ktr_val_t _t0 = r[103]; bp[0] = _t0; goto BODY_B53; }
BODY_B53: ;
    r[104] = bp[0];
    { ktr_val_t _t0 = r[104]; bp[0] = _t0; goto BODY_B54; }
BODY_B54: ;
    r[105] = bp[0];
    BODY_out = r[105]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n121(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[6] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n104(a0, a1);
    { ktr_val_t _sv = r[0]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B1; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B2; }
    default: ktr_fault(); } }
BODY_B1: ;
    r[1] = v_inj(0u, bp[0]);
    BODY_out = r[1]; goto BODY_EXIT;
BODY_B2: ;
    r[2] = bp[0];
    r[3] = v_proj(r[2], 1u);
    r[4] = v_proj(r[2], 0u);
    r[5] = bf_n137(a0, r[3], r[4]);
    BODY_out = r[5]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n122(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[17] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i >= (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_str("", 0u);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B8; }
BODY_B2: ;
    r[2] = op_wadd(a1, v_i64(1LL));
    r[3] = v_bool(v_cmp(r[2], a2) == 0);
    if ((r[3]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[4] = op_lget(a0, a1);
    { ktr_val_t _sv = r[4]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B4: ;
    r[5] = op_wsub(a2, a1);
    r[6] = op_ushr(r[5], v_i64(1LL));
    r[7] = op_wadd(a1, r[6]);
    r[8] = bf_n122(a0, a1, r[7], fdec, 1);
    r[9] = bf_n122(a0, r[7], a2, fdec, 1);
    r[10] = op_scat(r[8], r[9]);
    { ktr_val_t _t0 = r[10]; bp[0] = _t0; goto BODY_B7; }
BODY_B5: ;
    r[11] = v_list(NULL, 0u);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[12] = bp[0];
    r[13] = v_i64((int64_t)(r[12]).len);
    r[14] = bf_n19(r[12], v_i64(0LL), r[13], 0LL, 0);
    { ktr_val_t _t0 = r[14]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[15] = bp[0];
    { ktr_val_t _t0 = r[15]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[16] = bp[0];
    BODY_out = r[16]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n123(void) {
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[7] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_tup((const ktr_val_t[]){v_i64(0LL), v_i64(0LL)}, 2u);
    r[1] = v_tup((const ktr_val_t[]){v_i64(0LL), v_i64(0LL)}, 2u);
    r[2] = v_list(NULL, 0u);
    r[3] = v_tup((const ktr_val_t[]){v_i64(0LL), v_i64(0LL)}, 2u);
    r[4] = v_list(NULL, 0u);
    r[5] = v_list(NULL, 0u);
    r[6] = v_tup((const ktr_val_t[]){v_i64(0LL), v_i64(0LL), v_bool(0), v_bool(0), r[0], v_bool(0), r[1], r[2], v_i64(0LL), v_i64(0LL), r[3], r[4], r[5]}, 13u);
    BODY_out = r[6]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n124(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[13] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n7(a0, a1, a2, a3);
    r[1] = op_shl(r[0], v_i64(24LL));
    r[2] = op_wadd(a3, v_i64(1LL));
    r[3] = bf_n7(a0, a1, a2, r[2]);
    r[4] = op_shl(r[3], v_i64(16LL));
    r[5] = v_i64((r[1]).i | (r[4]).i);
    r[6] = op_wadd(a3, v_i64(2LL));
    r[7] = bf_n7(a0, a1, a2, r[6]);
    r[8] = op_shl(r[7], v_i64(8LL));
    r[9] = op_wadd(a3, v_i64(3LL));
    r[10] = bf_n7(a0, a1, a2, r[9]);
    r[11] = v_i64((r[8]).i | (r[10]).i);
    r[12] = v_i64((r[5]).i | (r[11]).i);
    BODY_out = r[12]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n125(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[9] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((int64_t)(a0).len);
    r[1] = v_bool(v_cmp(r[0], v_i64(0LL)) == 0);
    if ((r[1]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[2] = v_str("\133\135", 2u);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[3] = v_str("\133", 1u);
    r[4] = bf_n40(a0, v_i64(0LL), r[0], 0LL, 0);
    r[5] = v_str("\135", 1u);
    r[6] = op_scat(r[4], r[5]);
    r[7] = op_scat(r[3], r[6]);
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[8] = bp[0];
    BODY_out = r[8]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n126(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7, ktr_val_t a8, ktr_val_t a9, ktr_val_t a10, ktr_val_t a11) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    (void)a8;
    (void)a9;
    (void)a10;
    (void)a11;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[56] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n5(a4);
    r[1] = bf_n80(a4);
    r[2] = bf_n5(a5);
    r[3] = bf_n80(a5);
    r[4] = bf_n5(a6);
    r[5] = bf_n80(a6);
    r[6] = bf_n5(a7);
    r[7] = bf_n80(a7);
    r[8] = bf_n5(a8);
    r[9] = bf_n80(a8);
    r[10] = bf_n5(a9);
    r[11] = bf_n80(a9);
    r[12] = bf_n5(a10);
    r[13] = bf_n80(a10);
    r[14] = bf_n5(a11);
    r[15] = bf_n80(a11);
    r[16] = v_list((const ktr_val_t[]){r[0], r[1], r[2], r[3], r[4], r[5], r[6], r[7], r[8], r[9], r[10], r[11], r[12], r[13], r[14], r[15]}, 16u);
    r[17] = bf_n103(r[16], v_i64(16LL), 0LL, 0);
    r[18] = bf_n89(r[17], v_i64(0LL), a0, a1, a2, a3, 0LL, 0);
    r[19] = bf_n5(a0);
    r[20] = v_proj(r[18], 0u);
    r[21] = bf_n5(r[20]);
    r[22] = bf_n48(r[19], r[21]);
    r[23] = bf_n80(a0);
    r[24] = v_proj(r[18], 0u);
    r[25] = bf_n80(r[24]);
    r[26] = bf_n48(r[23], r[25]);
    r[27] = bf_n117(r[22], r[26]);
    r[28] = bf_n5(a1);
    r[29] = v_proj(r[18], 1u);
    r[30] = bf_n5(r[29]);
    r[31] = bf_n48(r[28], r[30]);
    r[32] = bf_n80(a1);
    r[33] = v_proj(r[18], 1u);
    r[34] = bf_n80(r[33]);
    r[35] = bf_n48(r[32], r[34]);
    r[36] = bf_n117(r[31], r[35]);
    r[37] = bf_n5(a2);
    r[38] = v_proj(r[18], 2u);
    r[39] = bf_n5(r[38]);
    r[40] = bf_n48(r[37], r[39]);
    r[41] = bf_n80(a2);
    r[42] = v_proj(r[18], 2u);
    r[43] = bf_n80(r[42]);
    r[44] = bf_n48(r[41], r[43]);
    r[45] = bf_n117(r[40], r[44]);
    r[46] = bf_n5(a3);
    r[47] = v_proj(r[18], 3u);
    r[48] = bf_n5(r[47]);
    r[49] = bf_n48(r[46], r[48]);
    r[50] = bf_n80(a3);
    r[51] = v_proj(r[18], 3u);
    r[52] = bf_n80(r[51]);
    r[53] = bf_n48(r[50], r[52]);
    r[54] = bf_n117(r[49], r[53]);
    r[55] = v_tup((const ktr_val_t[]){r[27], r[36], r[45], r[54]}, 4u);
    BODY_out = r[55]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n127(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[28] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n16(a0, a1, a2);
    { ktr_val_t _sv = r[0]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B1; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B2; }
    default: ktr_fault(); } }
BODY_B1: ;
    r[1] = v_inj(0u, bp[0]);
    BODY_out = r[1]; goto BODY_EXIT;
BODY_B2: ;
    r[2] = bp[0];
    r[3] = v_proj(r[2], 0u);
    r[4] = op_lpush(a3, r[3]);
    r[5] = v_proj(r[2], 1u);
    r[6] = bf_n141(a0, r[5], a2, 0LL, 0);
    r[7] = v_bool((r[6]).i >= (a2).i);
    if ((r[7]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[8] = v_str("\165\156\164\145\162\155\151\156\141\164\145\144\040\112\123\117\116\040\141\162\162\141\171", 23u);
    r[9] = v_inj(0u, r[8]);
    { ktr_val_t _t0 = r[9]; bp[0] = _t0; goto BODY_B14; }
BODY_B4: ;
    r[10] = bf_n106(a0, r[6]);
    r[11] = v_bool(v_cmp(r[10], v_i64(93LL)) == 0);
    if ((r[11]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[12] = op_wadd(r[6], v_i64(1LL));
    r[13] = v_tup((const ktr_val_t[]){r[4], r[12]}, 2u);
    r[14] = v_inj(1u, r[13]);
    { ktr_val_t _t0 = r[14]; bp[0] = _t0; goto BODY_B13; }
BODY_B6: ;
    r[15] = v_bool(v_cmp(r[10], v_i64(44LL)) == 0);
    if ((r[15]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    r[16] = op_wadd(r[6], v_i64(1LL));
    r[17] = bf_n141(a0, r[16], a2, 0LL, 0);
    r[18] = v_bool((r[17]).i >= (a2).i);
    if ((r[18]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B8: ;
    r[19] = v_str("\145\170\160\145\143\164\145\144\040\047\054\047\040\157\162\040\047\135\047\040\151\156\040\112\123\117\116\040\141\162\162\141\171", 33u);
    r[20] = v_inj(0u, r[19]);
    { ktr_val_t _t0 = r[20]; bp[0] = _t0; goto BODY_B12; }
BODY_B9: ;
    r[21] = v_str("\164\162\141\151\154\151\156\147\040\143\157\155\155\141\040\157\162\040\105\117\106\040\151\156\040\112\123\117\116\040\141\162\162\141\171", 35u);
    r[22] = v_inj(0u, r[21]);
    { ktr_val_t _t0 = r[22]; bp[0] = _t0; goto BODY_B11; }
BODY_B10: ;
    r[23] = bf_n127(a0, r[17], a2, r[4], fdec, 1);
    { ktr_val_t _t0 = r[23]; bp[0] = _t0; goto BODY_B11; }
BODY_B11: ;
    r[24] = bp[0];
    { ktr_val_t _t0 = r[24]; bp[0] = _t0; goto BODY_B12; }
BODY_B12: ;
    r[25] = bp[0];
    { ktr_val_t _t0 = r[25]; bp[0] = _t0; goto BODY_B13; }
BODY_B13: ;
    r[26] = bp[0];
    { ktr_val_t _t0 = r[26]; bp[0] = _t0; goto BODY_B14; }
BODY_B14: ;
    r[27] = bp[0];
    BODY_out = r[27]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n128(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[161] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_B22; goto BODY_B23; goto BODY_B24; goto BODY_B25; goto BODY_B26; goto BODY_B27; goto BODY_B28; goto BODY_B29; goto BODY_B30; goto BODY_B31; goto BODY_B32; goto BODY_B33; goto BODY_B34; goto BODY_B35; goto BODY_B36; goto BODY_B37; goto BODY_B38; goto BODY_B39; goto BODY_B40; goto BODY_B41; goto BODY_B42; goto BODY_B43; goto BODY_B44; goto BODY_B45; goto BODY_B46; goto BODY_B47; goto BODY_B48; goto BODY_B49; goto BODY_B50; goto BODY_B51; goto BODY_B52; goto BODY_B53; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n84(a0, a1, a2);
    { ktr_val_t _sv = r[0]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B1; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B2; }
    default: ktr_fault(); } }
BODY_B1: ;
    r[1] = v_inj(0u, bp[0]);
    BODY_out = r[1]; goto BODY_EXIT;
BODY_B2: ;
    r[2] = bp[0];
    r[3] = v_proj(r[2], 0u);
    r[4] = v_proj(r[2], 1u);
    r[5] = bf_n141(a0, r[4], a2, 0LL, 0);
    r[6] = v_bool((r[5]).i >= (a2).i);
    r[7] = bf_n106(a0, r[5]);
    r[8] = v_bool(v_cmp(r[7], v_i64(58LL)) != 0);
    r[9] = v_bool(((r[6]).i != 0) || ((r[8]).i != 0));
    if ((r[9]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[10] = v_str("\145\170\160\145\143\164\145\144\040\047\072\047\040\151\156\040\162\165\156\056\152\163\157\156", 24u);
    r[11] = v_inj(0u, r[10]);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B53; }
BODY_B4: ;
    r[12] = op_mget(a3, r[3]);
    { ktr_val_t _sv = r[12]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B5: ;
    { ktr_val_t _t0 = v_bool(0); bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[13] = bp[0];
    if ((r[13]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    r[14] = v_str("\144\165\160\154\151\143\141\164\145\040\146\151\145\154\144\040\151\156\040\162\165\156\056\152\163\157\156", 27u);
    r[15] = v_inj(0u, r[14]);
    { ktr_val_t _t0 = r[15]; bp[0] = _t0; goto BODY_B52; }
BODY_B8: ;
    r[16] = op_mput(a3, r[3], v_bool(1));
    r[17] = op_wadd(r[5], v_i64(1LL));
    r[18] = v_str("\166\145\162\163\151\157\156", 7u);
    r[19] = v_bool(v_cmp(r[3], r[18]) == 0);
    if ((r[19]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    r[20] = bf_n72(a0, r[17], a2);
    { ktr_val_t _sv = r[20]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B11; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B12; }
    default: ktr_fault(); } }
BODY_B10: ;
    r[21] = v_str("\145\156\164\162\171", 5u);
    r[22] = v_bool(v_cmp(r[3], r[21]) == 0);
    if ((r[22]).i != 0)
    { goto BODY_B13; }
    else
    { goto BODY_B14; }
BODY_B11: ;
    r[23] = v_inj(0u, bp[0]);
    BODY_out = r[23]; goto BODY_EXIT;
BODY_B12: ;
    r[24] = bp[0];
    r[25] = v_proj(r[24], 0u);
    r[26] = v_proj(a4, 1u);
    r[27] = v_proj(a4, 2u);
    r[28] = v_proj(a4, 3u);
    r[29] = v_proj(a4, 4u);
    r[30] = v_proj(a4, 5u);
    r[31] = v_proj(a4, 6u);
    r[32] = v_tup((const ktr_val_t[]){r[25], r[26], r[27], r[28], r[29], r[30], r[31]}, 7u);
    r[33] = v_proj(r[24], 1u);
    r[34] = v_tup((const ktr_val_t[]){r[32], r[33]}, 2u);
    r[35] = v_inj(1u, r[34]);
    { ktr_val_t _t0 = r[35]; bp[0] = _t0; goto BODY_B37; }
BODY_B13: ;
    r[36] = bf_n84(a0, r[17], a2);
    { ktr_val_t _sv = r[36]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B15; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B16; }
    default: ktr_fault(); } }
BODY_B14: ;
    r[37] = v_str("\151\156\160\165\164", 5u);
    r[38] = v_bool(v_cmp(r[3], r[37]) == 0);
    if ((r[38]).i != 0)
    { goto BODY_B17; }
    else
    { goto BODY_B18; }
BODY_B15: ;
    r[39] = v_inj(0u, bp[0]);
    BODY_out = r[39]; goto BODY_EXIT;
BODY_B16: ;
    r[40] = bp[0];
    r[41] = v_proj(a4, 0u);
    r[42] = v_proj(r[40], 0u);
    r[43] = v_proj(a4, 2u);
    r[44] = v_proj(a4, 3u);
    r[45] = v_proj(a4, 4u);
    r[46] = v_proj(a4, 5u);
    r[47] = v_proj(a4, 6u);
    r[48] = v_tup((const ktr_val_t[]){r[41], r[42], r[43], r[44], r[45], r[46], r[47]}, 7u);
    r[49] = v_proj(r[40], 1u);
    r[50] = v_tup((const ktr_val_t[]){r[48], r[49]}, 2u);
    r[51] = v_inj(1u, r[50]);
    { ktr_val_t _t0 = r[51]; bp[0] = _t0; goto BODY_B37; }
BODY_B17: ;
    r[52] = bf_n84(a0, r[17], a2);
    { ktr_val_t _sv = r[52]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B19; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B20; }
    default: ktr_fault(); } }
BODY_B18: ;
    r[53] = v_str("\143\157\155\160\151\154\145\162", 8u);
    r[54] = v_bool(v_cmp(r[3], r[53]) == 0);
    if ((r[54]).i != 0)
    { goto BODY_B21; }
    else
    { goto BODY_B22; }
BODY_B19: ;
    r[55] = v_inj(0u, bp[0]);
    BODY_out = r[55]; goto BODY_EXIT;
BODY_B20: ;
    r[56] = bp[0];
    r[57] = v_proj(a4, 0u);
    r[58] = v_proj(a4, 1u);
    r[59] = v_proj(r[56], 0u);
    r[60] = v_proj(a4, 3u);
    r[61] = v_proj(a4, 4u);
    r[62] = v_proj(a4, 5u);
    r[63] = v_proj(a4, 6u);
    r[64] = v_tup((const ktr_val_t[]){r[57], r[58], r[59], r[60], r[61], r[62], r[63]}, 7u);
    r[65] = v_proj(r[56], 1u);
    r[66] = v_tup((const ktr_val_t[]){r[64], r[65]}, 2u);
    r[67] = v_inj(1u, r[66]);
    { ktr_val_t _t0 = r[67]; bp[0] = _t0; goto BODY_B37; }
BODY_B21: ;
    r[68] = bf_n84(a0, r[17], a2);
    { ktr_val_t _sv = r[68]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B23; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B24; }
    default: ktr_fault(); } }
BODY_B22: ;
    r[69] = v_str("\155\141\170\137\163\164\145\160\163", 9u);
    r[70] = v_bool(v_cmp(r[3], r[69]) == 0);
    if ((r[70]).i != 0)
    { goto BODY_B25; }
    else
    { goto BODY_B26; }
BODY_B23: ;
    r[71] = v_inj(0u, bp[0]);
    BODY_out = r[71]; goto BODY_EXIT;
BODY_B24: ;
    r[72] = bp[0];
    r[73] = v_proj(a4, 0u);
    r[74] = v_proj(a4, 1u);
    r[75] = v_proj(a4, 2u);
    r[76] = v_proj(r[72], 0u);
    r[77] = v_proj(a4, 4u);
    r[78] = v_proj(a4, 5u);
    r[79] = v_proj(a4, 6u);
    r[80] = v_tup((const ktr_val_t[]){r[73], r[74], r[75], r[76], r[77], r[78], r[79]}, 7u);
    r[81] = v_proj(r[72], 1u);
    r[82] = v_tup((const ktr_val_t[]){r[80], r[81]}, 2u);
    r[83] = v_inj(1u, r[82]);
    { ktr_val_t _t0 = r[83]; bp[0] = _t0; goto BODY_B37; }
BODY_B25: ;
    r[84] = bf_n72(a0, r[17], a2);
    { ktr_val_t _sv = r[84]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B27; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B28; }
    default: ktr_fault(); } }
BODY_B26: ;
    r[85] = v_str("\155\141\170\137\144\145\160\164\150", 9u);
    r[86] = v_bool(v_cmp(r[3], r[85]) == 0);
    if ((r[86]).i != 0)
    { goto BODY_B29; }
    else
    { goto BODY_B30; }
BODY_B27: ;
    r[87] = v_inj(0u, bp[0]);
    BODY_out = r[87]; goto BODY_EXIT;
BODY_B28: ;
    r[88] = bp[0];
    r[89] = v_proj(a4, 0u);
    r[90] = v_proj(a4, 1u);
    r[91] = v_proj(a4, 2u);
    r[92] = v_proj(a4, 3u);
    r[93] = v_proj(r[88], 0u);
    r[94] = v_proj(a4, 5u);
    r[95] = v_proj(a4, 6u);
    r[96] = v_tup((const ktr_val_t[]){r[89], r[90], r[91], r[92], r[93], r[94], r[95]}, 7u);
    r[97] = v_proj(r[88], 1u);
    r[98] = v_tup((const ktr_val_t[]){r[96], r[97]}, 2u);
    r[99] = v_inj(1u, r[98]);
    { ktr_val_t _t0 = r[99]; bp[0] = _t0; goto BODY_B37; }
BODY_B29: ;
    r[100] = bf_n72(a0, r[17], a2);
    { ktr_val_t _sv = r[100]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B31; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B32; }
    default: ktr_fault(); } }
BODY_B30: ;
    r[101] = v_str("\143\157\155\160\162\145\163\163", 8u);
    r[102] = v_bool(v_cmp(r[3], r[101]) == 0);
    if ((r[102]).i != 0)
    { goto BODY_B33; }
    else
    { goto BODY_B34; }
BODY_B31: ;
    r[103] = v_inj(0u, bp[0]);
    BODY_out = r[103]; goto BODY_EXIT;
BODY_B32: ;
    r[104] = bp[0];
    r[105] = v_proj(a4, 0u);
    r[106] = v_proj(a4, 1u);
    r[107] = v_proj(a4, 2u);
    r[108] = v_proj(a4, 3u);
    r[109] = v_proj(a4, 4u);
    r[110] = v_proj(r[104], 0u);
    r[111] = v_proj(a4, 6u);
    r[112] = v_tup((const ktr_val_t[]){r[105], r[106], r[107], r[108], r[109], r[110], r[111]}, 7u);
    r[113] = v_proj(r[104], 1u);
    r[114] = v_tup((const ktr_val_t[]){r[112], r[113]}, 2u);
    r[115] = v_inj(1u, r[114]);
    { ktr_val_t _t0 = r[115]; bp[0] = _t0; goto BODY_B37; }
BODY_B33: ;
    r[116] = bf_n129(a0, r[17], a2);
    { ktr_val_t _sv = r[116]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B35; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B36; }
    default: ktr_fault(); } }
BODY_B34: ;
    r[117] = v_str("\165\156\153\156\157\167\156\040\146\151\145\154\144\040\151\156\040\162\165\156\056\152\163\157\156", 25u);
    r[118] = v_inj(0u, r[117]);
    { ktr_val_t _t0 = r[118]; bp[0] = _t0; goto BODY_B37; }
BODY_B35: ;
    r[119] = v_inj(0u, bp[0]);
    BODY_out = r[119]; goto BODY_EXIT;
BODY_B36: ;
    r[120] = bp[0];
    r[121] = v_proj(a4, 0u);
    r[122] = v_proj(a4, 1u);
    r[123] = v_proj(a4, 2u);
    r[124] = v_proj(a4, 3u);
    r[125] = v_proj(a4, 4u);
    r[126] = v_proj(a4, 5u);
    r[127] = v_proj(r[120], 0u);
    r[128] = v_tup((const ktr_val_t[]){r[121], r[122], r[123], r[124], r[125], r[126], r[127]}, 7u);
    r[129] = v_proj(r[120], 1u);
    r[130] = v_tup((const ktr_val_t[]){r[128], r[129]}, 2u);
    r[131] = v_inj(1u, r[130]);
    { ktr_val_t _t0 = r[131]; bp[0] = _t0; goto BODY_B37; }
BODY_B37: ;
    r[132] = bp[0];
    { ktr_val_t _sv = r[132]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B38; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B39; }
    default: ktr_fault(); } }
BODY_B38: ;
    r[133] = v_inj(0u, bp[0]);
    BODY_out = r[133]; goto BODY_EXIT;
BODY_B39: ;
    r[134] = bp[0];
    r[135] = v_proj(r[134], 0u);
    r[136] = v_proj(r[134], 1u);
    r[137] = bf_n141(a0, r[136], a2, 0LL, 0);
    r[138] = v_bool((r[137]).i >= (a2).i);
    if ((r[138]).i != 0)
    { goto BODY_B40; }
    else
    { goto BODY_B41; }
BODY_B40: ;
    r[139] = v_str("\165\156\164\145\162\155\151\156\141\164\145\144\040\162\165\156\056\152\163\157\156", 21u);
    r[140] = v_inj(0u, r[139]);
    { ktr_val_t _t0 = r[140]; bp[0] = _t0; goto BODY_B51; }
BODY_B41: ;
    r[141] = bf_n106(a0, r[137]);
    r[142] = v_bool(v_cmp(r[141], v_i64(125LL)) == 0);
    if ((r[142]).i != 0)
    { goto BODY_B42; }
    else
    { goto BODY_B43; }
BODY_B42: ;
    r[143] = v_i64((int64_t)(r[16]).len);
    r[144] = v_bool(v_cmp(r[143], v_i64(7LL)) != 0);
    if ((r[144]).i != 0)
    { goto BODY_B44; }
    else
    { goto BODY_B45; }
BODY_B43: ;
    r[145] = v_bool(v_cmp(r[141], v_i64(44LL)) == 0);
    if ((r[145]).i != 0)
    { goto BODY_B47; }
    else
    { goto BODY_B48; }
BODY_B44: ;
    r[146] = v_str("\155\151\163\163\151\156\147\040\146\151\145\154\144\040\151\156\040\162\165\156\056\152\163\157\156", 25u);
    r[147] = v_inj(0u, r[146]);
    { ktr_val_t _t0 = r[147]; bp[0] = _t0; goto BODY_B46; }
BODY_B45: ;
    r[148] = op_wadd(r[137], v_i64(1LL));
    r[149] = v_tup((const ktr_val_t[]){r[135], r[148]}, 2u);
    r[150] = v_inj(1u, r[149]);
    { ktr_val_t _t0 = r[150]; bp[0] = _t0; goto BODY_B46; }
BODY_B46: ;
    r[151] = bp[0];
    { ktr_val_t _t0 = r[151]; bp[0] = _t0; goto BODY_B50; }
BODY_B47: ;
    r[152] = op_wadd(r[137], v_i64(1LL));
    r[153] = bf_n128(a0, r[152], a2, r[16], r[135], fdec, 1);
    { ktr_val_t _t0 = r[153]; bp[0] = _t0; goto BODY_B49; }
BODY_B48: ;
    r[154] = v_str("\145\170\160\145\143\164\145\144\040\047\054\047\040\157\162\040\047\175\047\040\151\156\040\162\165\156\056\152\163\157\156", 31u);
    r[155] = v_inj(0u, r[154]);
    { ktr_val_t _t0 = r[155]; bp[0] = _t0; goto BODY_B49; }
BODY_B49: ;
    r[156] = bp[0];
    { ktr_val_t _t0 = r[156]; bp[0] = _t0; goto BODY_B50; }
BODY_B50: ;
    r[157] = bp[0];
    { ktr_val_t _t0 = r[157]; bp[0] = _t0; goto BODY_B51; }
BODY_B51: ;
    r[158] = bp[0];
    { ktr_val_t _t0 = r[158]; bp[0] = _t0; goto BODY_B52; }
BODY_B52: ;
    r[159] = bp[0];
    { ktr_val_t _t0 = r[159]; bp[0] = _t0; goto BODY_B53; }
BODY_B53: ;
    r[160] = bp[0];
    BODY_out = r[160]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n129(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[33] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n141(a0, a1, a2, 0LL, 0);
    r[1] = op_wadd(r[0], v_i64(4LL));
    r[2] = v_bool((r[1]).i <= (a2).i);
    r[3] = op_wadd(r[0], v_i64(4LL));
    r[4] = op_bslice(a0, r[0], r[3]);
    { ktr_val_t _sv = r[4]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B1; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B2; }
    default: ktr_fault(); } }
BODY_B1: ;
    r[5] = bp[0];
    r[6] = v_bytes((const uint8_t*)"", 0u);
    { ktr_val_t _t0 = r[6]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[7] = bp[0];
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[8] = bp[0];
    r[9] = v_bytes((const uint8_t*)"\164\162\165\145", 4u);
    r[10] = v_bool(v_cmp(r[8], r[9]) == 0);
    r[11] = v_bool(((r[2]).i != 0) && ((r[10]).i != 0));
    if ((r[11]).i != 0)
    { goto BODY_B4; }
    else
    { goto BODY_B5; }
BODY_B4: ;
    r[12] = op_wadd(r[0], v_i64(4LL));
    r[13] = v_tup((const ktr_val_t[]){v_bool(1), r[12]}, 2u);
    r[14] = v_inj(1u, r[13]);
    { ktr_val_t _t0 = r[14]; bp[0] = _t0; goto BODY_B12; }
BODY_B5: ;
    r[15] = op_wadd(r[0], v_i64(5LL));
    r[16] = v_bool((r[15]).i <= (a2).i);
    r[17] = op_wadd(r[0], v_i64(5LL));
    r[18] = op_bslice(a0, r[0], r[17]);
    { ktr_val_t _sv = r[18]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B7; }
    default: ktr_fault(); } }
BODY_B6: ;
    r[19] = bp[0];
    r[20] = v_bytes((const uint8_t*)"", 0u);
    { ktr_val_t _t0 = r[20]; bp[0] = _t0; goto BODY_B8; }
BODY_B7: ;
    r[21] = bp[0];
    { ktr_val_t _t0 = r[21]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[22] = bp[0];
    r[23] = v_bytes((const uint8_t*)"\146\141\154\163\145", 5u);
    r[24] = v_bool(v_cmp(r[22], r[23]) == 0);
    r[25] = v_bool(((r[16]).i != 0) && ((r[24]).i != 0));
    if ((r[25]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    r[26] = op_wadd(r[0], v_i64(5LL));
    r[27] = v_tup((const ktr_val_t[]){v_bool(0), r[26]}, 2u);
    r[28] = v_inj(1u, r[27]);
    { ktr_val_t _t0 = r[28]; bp[0] = _t0; goto BODY_B11; }
BODY_B10: ;
    r[29] = v_str("\145\170\160\145\143\164\145\144\040\112\123\117\116\040\142\157\157\154\145\141\156", 21u);
    r[30] = v_inj(0u, r[29]);
    { ktr_val_t _t0 = r[30]; bp[0] = _t0; goto BODY_B11; }
BODY_B11: ;
    r[31] = bp[0];
    { ktr_val_t _t0 = r[31]; bp[0] = _t0; goto BODY_B12; }
BODY_B12: ;
    r[32] = bp[0];
    BODY_out = r[32]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n130(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a3);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[24] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a3).i >= (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = a4; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[1] = v_proj(a4, 0u);
    r[2] = v_proj(a4, 1u);
    r[3] = v_proj(a4, 2u);
    r[4] = v_proj(a4, 3u);
    r[5] = bf_n38(a0, a1, a2, a3);
    r[6] = op_wadd(a3, v_i64(8LL));
    r[7] = bf_n38(a0, a1, a2, r[6]);
    r[8] = op_wadd(a3, v_i64(16LL));
    r[9] = bf_n38(a0, a1, a2, r[8]);
    r[10] = op_wadd(a3, v_i64(24LL));
    r[11] = bf_n38(a0, a1, a2, r[10]);
    r[12] = op_wadd(a3, v_i64(32LL));
    r[13] = bf_n38(a0, a1, a2, r[12]);
    r[14] = op_wadd(a3, v_i64(40LL));
    r[15] = bf_n38(a0, a1, a2, r[14]);
    r[16] = op_wadd(a3, v_i64(48LL));
    r[17] = bf_n38(a0, a1, a2, r[16]);
    r[18] = op_wadd(a3, v_i64(56LL));
    r[19] = bf_n38(a0, a1, a2, r[18]);
    r[20] = bf_n126(r[1], r[2], r[3], r[4], r[5], r[7], r[9], r[11], r[13], r[15], r[17], r[19]);
    r[21] = op_wadd(a3, v_i64(64LL));
    r[22] = bf_n130(a0, a1, a2, r[21], r[20], fdec, 1);
    { ktr_val_t _t0 = r[22]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[23] = bp[0];
    BODY_out = r[23]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n131(void) {
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[38] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_str("\141\042\142\134\143\047\144\012", 8u);
    r[1] = bf_n25(r[0]);
    r[2] = v_str("\042\141\134\042\142\134\134\143\047\144\134\156\042", 13u);
    r[3] = v_bool(v_cmp(r[1], r[2]) == 0);
    r[4] = op_req(r[3]);
    r[5] = v_str("\141\042\142\134\143\047\144\012", 8u);
    r[6] = bf_n98(r[5]);
    r[7] = v_str("\042\141\134\042\142\134\134\143\047\144\134\156\042", 13u);
    r[8] = v_bool(v_cmp(r[6], r[7]) == 0);
    r[9] = op_req(r[8]);
    r[10] = bf_n10(v_i64(-1LL));
    r[11] = v_str("\061\070\064\064\066\067\064\064\060\067\063\067\060\071\065\065\061\066\061\065", 20u);
    r[12] = v_bool(v_cmp(r[10], r[11]) == 0);
    r[13] = op_req(r[12]);
    r[14] = v_bytes((const uint8_t*)"\254\002", 2u);
    r[15] = bf_n104(r[14], v_i64(0LL));
    r[16] = v_tup((const ktr_val_t[]){v_i64(300LL), v_i64(2LL)}, 2u);
    r[17] = v_inj(1u, r[16]);
    r[18] = v_bool(v_cmp(r[15], r[17]) == 0);
    r[19] = op_req(r[18]);
    r[20] = v_bytes((const uint8_t*)"\200\000", 2u);
    r[21] = bf_n104(r[20], v_i64(0LL));
    r[22] = v_str("\156\157\156\155\151\156\151\155\141\154\040\125\114\105\102", 15u);
    r[23] = v_inj(0u, r[22]);
    r[24] = v_bool(v_cmp(r[21], r[23]) == 0);
    r[25] = op_req(r[24]);
    r[26] = v_bytes((const uint8_t*)"\200\200\200\200\200\200\200\200\200\177", 10u);
    r[27] = bf_n144(r[26], v_i64(0LL));
    r[28] = v_tup((const ktr_val_t[]){v_i64(-9223372036854775807LL - 1LL), v_i64(10LL)}, 2u);
    r[29] = v_inj(1u, r[28]);
    r[30] = v_bool(v_cmp(r[27], r[29]) == 0);
    r[31] = op_req(r[30]);
    r[32] = v_bytes((const uint8_t*)"\200\200\200\200\200\200\200\200\200\001", 10u);
    r[33] = bf_n144(r[32], v_i64(0LL));
    r[34] = v_str("\123\114\105\102\040\157\166\145\162\146\154\157\167", 13u);
    r[35] = v_inj(0u, r[34]);
    r[36] = v_bool(v_cmp(r[33], r[35]) == 0);
    r[37] = op_req(r[36]);
    BODY_out = r[37]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n132(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[4] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = op_ushr(a0, v_i64(4LL));
    r[1] = bf_n63(r[0]);
    r[2] = bf_n63(a0);
    r[3] = op_scat(r[1], r[2]);
    BODY_out = r[3]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n133(void) {
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[40] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_str("\133\055\071\062\062\063\063\067\062\060\063\066\070\065\064\067\067\065\070\060\070\054\040\060\054\040\071\062\062\063\063\067\062\060\063\066\070\065\064\067\067\065\070\060\067\135", 46u);
    r[1] = v_bytes((const uint8_t*)(r[0]).ptr, (r[0]).len);
    r[2] = bf_n113(r[1]);
    r[3] = v_list((const ktr_val_t[]){v_i64(-9223372036854775807LL - 1LL), v_i64(0LL), v_i64(9223372036854775807LL)}, 3u);
    r[4] = v_inj(1u, r[3]);
    r[5] = v_bool(v_cmp(r[2], r[4]) == 0);
    r[6] = op_req(r[5]);
    r[7] = v_list((const ktr_val_t[]){v_i64(-7LL), v_i64(3LL), v_i64(42LL)}, 3u);
    r[8] = bf_n49(r[7]);
    r[9] = v_str("\133\055\067\054\063\054\064\062\135", 9u);
    r[10] = v_bytes((const uint8_t*)(r[9]).ptr, (r[9]).len);
    r[11] = v_bool(v_cmp(r[8], r[10]) == 0);
    r[12] = op_req(r[11]);
    r[13] = bf_n20(v_i64(16LL), v_i64(9223372036854775807LL), v_i64(1LL));
    r[14] = v_bool(v_cmp(r[13], v_i64(1LL)) == 0);
    r[15] = op_req(r[14]);
    r[16] = bf_n20(v_i64(19LL), v_i64(-9223372036854775807LL - 1LL), v_i64(-1LL));
    r[17] = v_bool(v_cmp(r[16], v_i64(1LL)) == 0);
    r[18] = op_req(r[17]);
    r[19] = bf_n20(v_i64(19LL), v_i64(10LL), v_i64(0LL));
    r[20] = v_bool(v_cmp(r[19], v_i64(2LL)) == 0);
    r[21] = op_req(r[20]);
    r[22] = bf_n70(v_i64(30LL), v_i64(-1LL), v_i64(57LL));
    r[23] = v_bool(v_cmp(r[22], v_i64(127LL)) == 0);
    r[24] = op_req(r[23]);
    r[25] = bf_n13(v_i64(-1LL), v_i64(0LL));
    r[26] = v_bool(v_cmp(r[25], v_i64(1LL)) == 0);
    r[27] = op_req(r[26]);
    r[28] = bf_n13(v_i64(5LL), v_i64(5LL));
    r[29] = v_bool(v_cmp(r[28], v_i64(2LL)) == 0);
    r[30] = op_req(r[29]);
    r[31] = bf_n13(v_i64(4LL), v_i64(5LL));
    r[32] = v_bool(v_cmp(r[31], v_i64(0LL)) == 0);
    r[33] = op_req(r[32]);
    r[34] = bf_n119(v_i64(10LL));
    r[35] = v_bool(v_cmp(r[34], v_i64(500000LL)) == 0);
    r[36] = op_req(r[35]);
    r[37] = bf_n119(v_i64(1000000LL));
    r[38] = v_bool(v_cmp(r[37], v_i64(8000000LL)) == 0);
    r[39] = op_req(r[38]);
    BODY_out = r[39]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n134(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[24] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = op_wadd(a1, v_i64(4LL));
    r[1] = v_i64((int64_t)(a0).len);
    r[2] = v_bool((r[0]).i > (r[1]).i);
    if ((r[2]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[3] = v_str("\164\162\165\156\143\141\164\145\144\040\141\164\040", 13u);
    r[4] = bf_n2(a1);
    r[5] = op_scat(r[3], r[4]);
    r[6] = v_inj(0u, r[5]);
    { ktr_val_t _t0 = r[6]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[7] = bf_n106(a0, a1);
    r[8] = op_wadd(a1, v_i64(1LL));
    r[9] = bf_n106(a0, r[8]);
    r[10] = op_wadd(a1, v_i64(2LL));
    r[11] = bf_n106(a0, r[10]);
    r[12] = op_wadd(a1, v_i64(3LL));
    r[13] = bf_n106(a0, r[12]);
    r[14] = op_shl(r[9], v_i64(8LL));
    r[15] = v_i64((r[7]).i | (r[14]).i);
    r[16] = op_shl(r[11], v_i64(16LL));
    r[17] = op_shl(r[13], v_i64(24LL));
    r[18] = v_i64((r[16]).i | (r[17]).i);
    r[19] = v_i64((r[15]).i | (r[18]).i);
    r[20] = op_wadd(a1, v_i64(4LL));
    r[21] = v_tup((const ktr_val_t[]){r[19], r[20]}, 2u);
    r[22] = v_inj(1u, r[21]);
    { ktr_val_t _t0 = r[22]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[23] = bp[0];
    BODY_out = r[23]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n135(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[17] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i >= (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_str("", 0u);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B8; }
BODY_B2: ;
    r[2] = op_wadd(a1, v_i64(1LL));
    r[3] = v_bool(v_cmp(r[2], a2) == 0);
    if ((r[3]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[4] = op_lget(a0, a1);
    { ktr_val_t _sv = r[4]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B4: ;
    r[5] = op_wsub(a2, a1);
    r[6] = op_ushr(r[5], v_i64(1LL));
    r[7] = op_wadd(a1, r[6]);
    r[8] = bf_n135(a0, a1, r[7], fdec, 1);
    r[9] = v_str("\054", 1u);
    r[10] = bf_n135(a0, r[7], a2, fdec, 1);
    r[11] = op_scat(r[9], r[10]);
    r[12] = op_scat(r[8], r[11]);
    { ktr_val_t _t0 = r[12]; bp[0] = _t0; goto BODY_B7; }
BODY_B5: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[13] = bp[0];
    r[14] = bf_n2(r[13]);
    { ktr_val_t _t0 = r[14]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[15] = bp[0];
    { ktr_val_t _t0 = r[15]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[16] = bp[0];
    BODY_out = r[16]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n136(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[3] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = op_wsub(a0, a1);
    r[1] = v_bool((r[0]).i < (v_i64(0LL)).i);
    if ((r[1]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    { ktr_val_t _t0 = r[0]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[2] = bp[0];
    BODY_out = r[2]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n137(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[24] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i < (v_i64(0LL)).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_str("\163\151\172\145\040\157\166\145\162\146\154\157\167", 13u);
    r[2] = v_inj(0u, r[1]);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B9; }
BODY_B2: ;
    r[3] = op_wadd(a1, a2);
    r[4] = v_bool((r[3]).i < (a1).i);
    r[5] = v_i64((int64_t)(a0).len);
    r[6] = v_bool((r[3]).i > (r[5]).i);
    r[7] = v_bool(((r[4]).i != 0) || ((r[6]).i != 0));
    if ((r[7]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[8] = v_str("\164\162\165\156\143\141\164\145\144\040\141\164\040", 13u);
    r[9] = bf_n2(a1);
    r[10] = op_scat(r[8], r[9]);
    r[11] = v_inj(0u, r[10]);
    { ktr_val_t _t0 = r[11]; bp[0] = _t0; goto BODY_B8; }
BODY_B4: ;
    r[12] = op_bslice(a0, a1, r[3]);
    { ktr_val_t _sv = r[12]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B5: ;
    r[13] = bp[0];
    r[14] = v_str("\164\162\165\156\143\141\164\145\144\040\141\164\040", 13u);
    r[15] = bf_n2(a1);
    r[16] = op_scat(r[14], r[15]);
    r[17] = v_inj(0u, r[16]);
    { ktr_val_t _t0 = r[17]; bp[0] = _t0; goto BODY_B7; }
BODY_B6: ;
    r[18] = bp[0];
    r[19] = v_tup((const ktr_val_t[]){r[18], r[3]}, 2u);
    r[20] = v_inj(1u, r[19]);
    { ktr_val_t _t0 = r[20]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[21] = bp[0];
    { ktr_val_t _t0 = r[21]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[22] = bp[0];
    { ktr_val_t _t0 = r[22]; bp[0] = _t0; goto BODY_B9; }
BODY_B9: ;
    r[23] = bp[0];
    BODY_out = r[23]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n138(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[18] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i >= (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_str("", 0u);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B8; }
BODY_B2: ;
    r[2] = op_wadd(a1, v_i64(1LL));
    r[3] = v_bool(v_cmp(r[2], a2) == 0);
    if ((r[3]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[4] = op_lget(a0, a1);
    { ktr_val_t _sv = r[4]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B4: ;
    r[5] = op_wsub(a2, a1);
    r[6] = op_ushr(r[5], v_i64(1LL));
    r[7] = op_wadd(a1, r[6]);
    r[8] = bf_n138(a0, a1, r[7], fdec, 1);
    r[9] = v_str("\054\040", 2u);
    r[10] = bf_n138(a0, r[7], a2, fdec, 1);
    r[11] = op_scat(r[9], r[10]);
    r[12] = op_scat(r[8], r[11]);
    { ktr_val_t _t0 = r[12]; bp[0] = _t0; goto BODY_B7; }
BODY_B5: ;
    r[13] = v_tup((const ktr_val_t[]){v_i64(0LL), v_i64(0LL)}, 2u);
    { ktr_val_t _t0 = r[13]; bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[14] = bp[0];
    r[15] = bf_n143(r[14]);
    { ktr_val_t _t0 = r[15]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[16] = bp[0];
    { ktr_val_t _t0 = r[16]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[17] = bp[0];
    BODY_out = r[17]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n139(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[52] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n18(a0, a1);
    { ktr_val_t _sv = r[0]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B1; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B2; }
    default: ktr_fault(); } }
BODY_B1: ;
    r[1] = v_inj(0u, bp[0]);
    BODY_out = r[1]; goto BODY_EXIT;
BODY_B2: ;
    r[2] = bp[0];
    r[3] = v_proj(r[2], 0u);
    r[4] = v_bool(!(r[3]).i);
    if ((r[4]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[5] = v_list(NULL, 0u);
    r[6] = v_tup((const ktr_val_t[]){v_bool(0), r[5], v_i64(0LL)}, 3u);
    r[7] = v_proj(r[2], 1u);
    r[8] = v_tup((const ktr_val_t[]){r[6], r[7], a6, a7}, 4u);
    r[9] = v_inj(1u, r[8]);
    { ktr_val_t _t0 = r[9]; bp[0] = _t0; goto BODY_B20; }
BODY_B4: ;
    r[10] = v_proj(r[2], 1u);
    r[11] = bf_n81(a0, r[10]);
    { ktr_val_t _sv = r[11]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B5; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B6; }
    default: ktr_fault(); } }
BODY_B5: ;
    r[12] = v_inj(0u, bp[0]);
    BODY_out = r[12]; goto BODY_EXIT;
BODY_B6: ;
    r[13] = bp[0];
    r[14] = v_proj(r[13], 0u);
    r[15] = v_bool((r[14]).i <= (v_i64(0LL)).i);
    if ((r[15]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    r[16] = v_str("\145\155\160\164\171\040\162\145\147\151\157\156", 12u);
    r[17] = v_inj(0u, r[16]);
    { ktr_val_t _t0 = r[17]; bp[0] = _t0; goto BODY_B19; }
BODY_B8: ;
    r[18] = v_proj(r[13], 1u);
    r[19] = v_list(NULL, 0u);
    r[20] = v_map(NULL, 0u);
    r[21] = bf_n52(a0, r[18], v_i64(0LL), r[14], a2, a3, a4, a5, r[19], r[20], v_i64(-1LL), a6, a7, v_i64(0LL), 0LL, 0);
    { ktr_val_t _sv = r[21]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B9; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B10; }
    default: ktr_fault(); } }
BODY_B9: ;
    r[22] = v_inj(0u, bp[0]);
    BODY_out = r[22]; goto BODY_EXIT;
BODY_B10: ;
    r[23] = bp[0];
    r[24] = v_proj(r[23], 0u);
    r[25] = v_proj(r[23], 1u);
    r[26] = v_proj(r[23], 2u);
    r[27] = v_proj(r[23], 3u);
    r[28] = v_proj(r[23], 4u);
    r[29] = v_proj(r[23], 5u);
    r[30] = v_proj(r[23], 6u);
    r[31] = v_i64((int64_t)(r[25]).len);
    r[32] = v_bool(v_cmp(r[31], v_i64(0LL)) == 0);
    if ((r[32]).i != 0)
    { goto BODY_B11; }
    else
    { goto BODY_B12; }
BODY_B11: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B13; }
BODY_B12: ;
    r[33] = op_wadd(r[26], v_i64(1LL));
    { ktr_val_t _t0 = r[33]; bp[0] = _t0; goto BODY_B13; }
BODY_B13: ;
    r[34] = bp[0];
    r[35] = v_bool(v_cmp(r[31], r[34]) != 0);
    if ((r[35]).i != 0)
    { goto BODY_B14; }
    else
    { goto BODY_B15; }
BODY_B14: ;
    r[36] = v_str("\156\157\156\055\144\145\156\163\145\040\162\145\147\151\163\164\145\162\040\111\104\163", 22u);
    r[37] = v_inj(0u, r[36]);
    { ktr_val_t _t0 = r[37]; bp[0] = _t0; goto BODY_B18; }
BODY_B15: ;
    r[38] = bf_n28(r[24], v_i64(0LL), r[14], 0LL, 0);
    { ktr_val_t _sv = r[38]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B16; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B17; }
    default: ktr_fault(); } }
BODY_B16: ;
    r[39] = v_inj(0u, bp[0]);
    BODY_out = r[39]; goto BODY_EXIT;
BODY_B17: ;
    r[40] = bp[0];
    r[41] = op_wmul(r[30], v_i64(2LL));
    r[42] = op_wadd(r[41], r[14]);
    r[43] = op_wadd(r[42], v_i64(4LL));
    r[44] = v_list(NULL, 0u);
    r[45] = bf_n109(r[24], v_i64(0LL), r[14], r[43], r[44], 0LL, 0);
    r[46] = v_tup((const ktr_val_t[]){v_bool(1), r[45], r[31]}, 3u);
    r[47] = v_tup((const ktr_val_t[]){r[46], r[27], r[28], r[29]}, 4u);
    r[48] = v_inj(1u, r[47]);
    { ktr_val_t _t0 = r[48]; bp[0] = _t0; goto BODY_B18; }
BODY_B18: ;
    r[49] = bp[0];
    { ktr_val_t _t0 = r[49]; bp[0] = _t0; goto BODY_B19; }
BODY_B19: ;
    r[50] = bp[0];
    { ktr_val_t _t0 = r[50]; bp[0] = _t0; goto BODY_B20; }
BODY_B20: ;
    r[51] = bp[0];
    BODY_out = r[51]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n140(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, v_i64(0LL));
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[9] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a2).i <= (v_i64(0LL)).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[1] = v_inj(1u, a1);
    { ktr_val_t _t0 = r[1]; bp[0] = _t0; goto BODY_B5; }
BODY_B2: ;
    r[2] = bf_n24(a0, a1, a3);
    { ktr_val_t _sv = r[2]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    r[3] = v_inj(0u, bp[0]);
    BODY_out = r[3]; goto BODY_EXIT;
BODY_B4: ;
    r[4] = bp[0];
    r[5] = v_proj(r[4], 1u);
    r[6] = op_wsub(a2, v_i64(1LL));
    r[7] = bf_n140(a0, r[5], r[6], a3, fdec, 1);
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B5; }
BODY_B5: ;
    r[8] = bp[0];
    BODY_out = r[8]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n141(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, int64_t pdec, int has_pdec) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)pdec; (void)has_pdec;
    int64_t fdec = 0; (void)fdec; { ktr_val_t DEC_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto DEC_B0; goto DEC_EXIT; }
    goto DEC_B0;
DEC_B0: ;
    r[0] = bf_n136(a2, a1);
    DEC_out = r[0]; goto DEC_EXIT;
DEC_EXIT: ;
      if (has_pdec && (DEC_out.i < 0 || DEC_out.i >= pdec)) ktr_fault(); fdec = DEC_out.i; }
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[7] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_bool((a1).i >= (a2).i);
    if ((r[0]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = a1; bp[0] = _t0; goto BODY_B6; }
BODY_B2: ;
    r[1] = bf_n106(a0, a1);
    r[2] = bf_n60(r[1]);
    if ((r[2]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[3] = op_wadd(a1, v_i64(1LL));
    r[4] = bf_n141(a0, r[3], a2, fdec, 1);
    { ktr_val_t _t0 = r[4]; bp[0] = _t0; goto BODY_B5; }
BODY_B4: ;
    { ktr_val_t _t0 = a1; bp[0] = _t0; goto BODY_B5; }
BODY_B5: ;
    r[5] = bp[0];
    { ktr_val_t _t0 = r[5]; bp[0] = _t0; goto BODY_B6; }
BODY_B6: ;
    r[6] = bp[0];
    BODY_out = r[6]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n142(void) {
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[5] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n117(v_i64(1779033703LL), v_i64(3144134277LL));
    r[1] = bf_n117(v_i64(1013904242LL), v_i64(2773480762LL));
    r[2] = bf_n117(v_i64(1359893119LL), v_i64(2600822924LL));
    r[3] = bf_n117(v_i64(528734635LL), v_i64(1541459225LL));
    r[4] = v_tup((const ktr_val_t[]){r[0], r[1], r[2], r[3]}, 4u);
    BODY_out = r[4]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n143(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[34] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_proj(a0, 0u);
    r[1] = v_proj(a0, 1u);
    r[2] = v_bool(v_cmp(r[0], v_i64(0LL)) == 0);
    if ((r[2]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[3] = v_str("\125\156\151\164", 4u);
    { ktr_val_t _t0 = r[3]; bp[0] = _t0; goto BODY_B15; }
BODY_B2: ;
    r[4] = v_bool(v_cmp(r[0], v_i64(1LL)) == 0);
    if ((r[4]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[5] = v_str("\102\151\164\050\146\141\154\163\145\051", 10u);
    { ktr_val_t _t0 = r[5]; bp[0] = _t0; goto BODY_B15; }
BODY_B4: ;
    r[6] = v_bool(v_cmp(r[0], v_i64(2LL)) == 0);
    if ((r[6]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[7] = v_str("\102\151\164\050\164\162\165\145\051", 9u);
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B15; }
BODY_B6: ;
    r[8] = v_bool(v_cmp(r[0], v_i64(3LL)) == 0);
    if ((r[8]).i != 0)
    { goto BODY_B7; }
    else
    { goto BODY_B8; }
BODY_B7: ;
    r[9] = v_str("\111\156\164\050", 4u);
    r[10] = bf_n2(r[1]);
    r[11] = v_str("\051", 1u);
    r[12] = op_scat(r[10], r[11]);
    r[13] = op_scat(r[9], r[12]);
    { ktr_val_t _t0 = r[13]; bp[0] = _t0; goto BODY_B15; }
BODY_B8: ;
    r[14] = v_bool(v_cmp(r[0], v_i64(4LL)) == 0);
    if ((r[14]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    r[15] = v_str("\120\141\162\141\155\050", 6u);
    r[16] = bf_n2(r[1]);
    r[17] = v_str("\051", 1u);
    r[18] = op_scat(r[16], r[17]);
    r[19] = op_scat(r[15], r[18]);
    { ktr_val_t _t0 = r[19]; bp[0] = _t0; goto BODY_B15; }
BODY_B10: ;
    r[20] = v_bool(v_cmp(r[0], v_i64(5LL)) == 0);
    if ((r[20]).i != 0)
    { goto BODY_B11; }
    else
    { goto BODY_B12; }
BODY_B11: ;
    r[21] = v_str("\122\145\163\165\154\164", 6u);
    { ktr_val_t _t0 = r[21]; bp[0] = _t0; goto BODY_B15; }
BODY_B12: ;
    r[22] = v_bool(v_cmp(r[0], v_i64(6LL)) == 0);
    if ((r[22]).i != 0)
    { goto BODY_B13; }
    else
    { goto BODY_B14; }
BODY_B13: ;
    r[23] = v_str("\123\154\157\164\050", 5u);
    r[24] = bf_n2(r[1]);
    r[25] = v_str("\051", 1u);
    r[26] = op_scat(r[24], r[25]);
    r[27] = op_scat(r[23], r[26]);
    { ktr_val_t _t0 = r[27]; bp[0] = _t0; goto BODY_B15; }
BODY_B14: ;
    r[28] = v_str("\122\145\147\050", 4u);
    r[29] = bf_n2(r[1]);
    r[30] = v_str("\051", 1u);
    r[31] = op_scat(r[29], r[30]);
    r[32] = op_scat(r[28], r[31]);
    { ktr_val_t _t0 = r[32]; bp[0] = _t0; goto BODY_B15; }
BODY_B15: ;
    r[33] = bp[0];
    BODY_out = r[33]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n144(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[1] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n108(a0, a1, v_i64(0LL), v_i64(0LL), 0LL, 0);
    BODY_out = r[0]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n145(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[10] = {0}; (void)r;
    if (0) { goto BODY_B0; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = op_ushr(a0, v_i64(24LL));
    r[1] = bf_n90(r[0]);
    r[2] = op_ushr(a0, v_i64(16LL));
    r[3] = bf_n90(r[2]);
    r[4] = op_bcat(r[1], r[3]);
    r[5] = op_ushr(a0, v_i64(8LL));
    r[6] = bf_n90(r[5]);
    r[7] = bf_n90(a0);
    r[8] = op_bcat(r[6], r[7]);
    r[9] = op_bcat(r[4], r[8]);
    BODY_out = r[9]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n146(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[35] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_B10; goto BODY_B11; goto BODY_B12; goto BODY_B13; goto BODY_B14; goto BODY_B15; goto BODY_B16; goto BODY_B17; goto BODY_B18; goto BODY_B19; goto BODY_B20; goto BODY_B21; goto BODY_B22; goto BODY_B23; goto BODY_B24; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((int64_t)(a1).len);
    r[1] = v_bool(v_cmp(r[0], v_i64(1LL)) != 0);
    if ((r[1]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    { ktr_val_t _t0 = v_bool(0); bp[0] = _t0; goto BODY_B24; }
BODY_B2: ;
    r[2] = op_lget(a1, v_i64(0LL));
    { ktr_val_t _sv = r[2]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B3; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B4; }
    default: ktr_fault(); } }
BODY_B3: ;
    { ktr_val_t _t0 = v_i64(-1LL); bp[0] = _t0; goto BODY_B4; }
BODY_B4: ;
    r[3] = bp[0];
    r[4] = v_bool(v_cmp(r[3], v_i64(3LL)) != 0);
    if ((r[4]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    { ktr_val_t _t0 = v_bool(0); bp[0] = _t0; goto BODY_B23; }
BODY_B6: ;
    r[5] = op_lget(a0, a2);
    { ktr_val_t _sv = r[5]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B7; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B8; }
    default: ktr_fault(); } }
BODY_B7: ;
    r[6] = v_list(NULL, 0u);
    r[7] = v_tup((const ktr_val_t[]){v_i64(0LL), r[6]}, 2u);
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[8] = bp[0];
    r[9] = v_proj(r[8], 1u);
    r[10] = v_proj(r[8], 0u);
    r[11] = v_bool(v_cmp(r[10], v_i64(17LL)) != 0);
    if ((r[11]).i != 0)
    { goto BODY_B9; }
    else
    { goto BODY_B10; }
BODY_B9: ;
    { ktr_val_t _t0 = v_bool(0); bp[0] = _t0; goto BODY_B22; }
BODY_B10: ;
    r[12] = v_i64((int64_t)(r[9]).len);
    r[13] = v_bool(v_cmp(r[12], v_i64(2LL)) != 0);
    if ((r[13]).i != 0)
    { goto BODY_B11; }
    else
    { goto BODY_B12; }
BODY_B11: ;
    { ktr_val_t _t0 = v_bool(0); bp[0] = _t0; goto BODY_B21; }
BODY_B12: ;
    r[14] = op_lget(r[9], v_i64(0LL));
    { ktr_val_t _sv = r[14]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B13; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B14; }
    default: ktr_fault(); } }
BODY_B13: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B14; }
BODY_B14: ;
    r[15] = bp[0];
    r[16] = op_lget(a0, r[15]);
    { ktr_val_t _sv = r[16]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B15; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B16; }
    default: ktr_fault(); } }
BODY_B15: ;
    r[17] = v_list(NULL, 0u);
    r[18] = v_tup((const ktr_val_t[]){v_i64(0LL), r[17]}, 2u);
    { ktr_val_t _t0 = r[18]; bp[0] = _t0; goto BODY_B16; }
BODY_B16: ;
    r[19] = bp[0];
    r[20] = v_proj(r[19], 0u);
    r[21] = op_lget(r[9], v_i64(1LL));
    { ktr_val_t _sv = r[21]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B17; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B18; }
    default: ktr_fault(); } }
BODY_B17: ;
    { ktr_val_t _t0 = v_i64(0LL); bp[0] = _t0; goto BODY_B18; }
BODY_B18: ;
    r[22] = bp[0];
    r[23] = op_lget(a0, r[22]);
    { ktr_val_t _sv = r[23]; switch (_sv.tag) {
    case 0:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B19; }
    case 1:
    { ktr_val_t _t0 = v_payload(_sv); bp[0] = _t0; goto BODY_B20; }
    default: ktr_fault(); } }
BODY_B19: ;
    r[24] = v_list(NULL, 0u);
    r[25] = v_tup((const ktr_val_t[]){v_i64(0LL), r[24]}, 2u);
    { ktr_val_t _t0 = r[25]; bp[0] = _t0; goto BODY_B20; }
BODY_B20: ;
    r[26] = bp[0];
    r[27] = v_proj(r[26], 0u);
    r[28] = v_bool(v_cmp(r[20], v_i64(4LL)) == 0);
    r[29] = v_bool(v_cmp(r[27], v_i64(3LL)) == 0);
    r[30] = v_bool(((r[28]).i != 0) && ((r[29]).i != 0));
    { ktr_val_t _t0 = r[30]; bp[0] = _t0; goto BODY_B21; }
BODY_B21: ;
    r[31] = bp[0];
    { ktr_val_t _t0 = r[31]; bp[0] = _t0; goto BODY_B22; }
BODY_B22: ;
    r[32] = bp[0];
    { ktr_val_t _t0 = r[32]; bp[0] = _t0; goto BODY_B23; }
BODY_B23: ;
    r[33] = bp[0];
    { ktr_val_t _t0 = r[33]; bp[0] = _t0; goto BODY_B24; }
BODY_B24: ;
    r[34] = bp[0];
    BODY_out = r[34]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n147(ktr_val_t a0, ktr_val_t a1) {
    (void)a0;
    (void)a1;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[44] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_B4; goto BODY_B5; goto BODY_B6; goto BODY_B7; goto BODY_B8; goto BODY_B9; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = bf_n106(a0, a1);
    r[1] = v_bool((r[0]).i < (v_i64(128LL)).i);
    if ((r[1]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[2] = v_tup((const ktr_val_t[]){r[0], v_i64(1LL)}, 2u);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B9; }
BODY_B2: ;
    r[3] = v_bool((r[0]).i < (v_i64(224LL)).i);
    if ((r[3]).i != 0)
    { goto BODY_B3; }
    else
    { goto BODY_B4; }
BODY_B3: ;
    r[4] = op_wadd(a1, v_i64(1LL));
    r[5] = bf_n106(a0, r[4]);
    r[6] = v_i64((r[5]).i & (v_i64(63LL)).i);
    r[7] = v_i64((r[0]).i & (v_i64(31LL)).i);
    r[8] = op_shl(r[7], v_i64(6LL));
    r[9] = v_i64((r[8]).i | (r[6]).i);
    r[10] = v_tup((const ktr_val_t[]){r[9], v_i64(2LL)}, 2u);
    { ktr_val_t _t0 = r[10]; bp[0] = _t0; goto BODY_B8; }
BODY_B4: ;
    r[11] = v_bool((r[0]).i < (v_i64(240LL)).i);
    if ((r[11]).i != 0)
    { goto BODY_B5; }
    else
    { goto BODY_B6; }
BODY_B5: ;
    r[12] = op_wadd(a1, v_i64(1LL));
    r[13] = bf_n106(a0, r[12]);
    r[14] = v_i64((r[13]).i & (v_i64(63LL)).i);
    r[15] = op_wadd(a1, v_i64(2LL));
    r[16] = bf_n106(a0, r[15]);
    r[17] = v_i64((r[16]).i & (v_i64(63LL)).i);
    r[18] = v_i64((r[0]).i & (v_i64(15LL)).i);
    r[19] = op_shl(r[18], v_i64(12LL));
    r[20] = op_shl(r[14], v_i64(6LL));
    r[21] = v_i64((r[20]).i | (r[17]).i);
    r[22] = v_i64((r[19]).i | (r[21]).i);
    r[23] = v_tup((const ktr_val_t[]){r[22], v_i64(3LL)}, 2u);
    { ktr_val_t _t0 = r[23]; bp[0] = _t0; goto BODY_B7; }
BODY_B6: ;
    r[24] = op_wadd(a1, v_i64(1LL));
    r[25] = bf_n106(a0, r[24]);
    r[26] = v_i64((r[25]).i & (v_i64(63LL)).i);
    r[27] = op_wadd(a1, v_i64(2LL));
    r[28] = bf_n106(a0, r[27]);
    r[29] = v_i64((r[28]).i & (v_i64(63LL)).i);
    r[30] = op_wadd(a1, v_i64(3LL));
    r[31] = bf_n106(a0, r[30]);
    r[32] = v_i64((r[31]).i & (v_i64(63LL)).i);
    r[33] = v_i64((r[0]).i & (v_i64(7LL)).i);
    r[34] = op_shl(r[33], v_i64(18LL));
    r[35] = op_shl(r[26], v_i64(12LL));
    r[36] = op_shl(r[29], v_i64(6LL));
    r[37] = v_i64((r[36]).i | (r[32]).i);
    r[38] = v_i64((r[35]).i | (r[37]).i);
    r[39] = v_i64((r[34]).i | (r[38]).i);
    r[40] = v_tup((const ktr_val_t[]){r[39], v_i64(4LL)}, 2u);
    { ktr_val_t _t0 = r[40]; bp[0] = _t0; goto BODY_B7; }
BODY_B7: ;
    r[41] = bp[0];
    { ktr_val_t _t0 = r[41]; bp[0] = _t0; goto BODY_B8; }
BODY_B8: ;
    r[42] = bp[0];
    { ktr_val_t _t0 = r[42]; bp[0] = _t0; goto BODY_B9; }
BODY_B9: ;
    r[43] = bp[0];
    BODY_out = r[43]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

KTR_MAYBE_UNUSED static ktr_val_t bf_n148(ktr_val_t a0) {
    (void)a0;
    ktr_val_t res = v_unit();
    { ktr_val_t BODY_out = v_unit();
    ktr_val_t r[9] = {0}; (void)r;
    ktr_val_t bp[1] = {0}; (void)bp;
    if (0) { goto BODY_B0; goto BODY_B1; goto BODY_B2; goto BODY_B3; goto BODY_EXIT; }
    goto BODY_B0;
BODY_B0: ;
    r[0] = v_i64((int64_t)(a0).len);
    r[1] = v_bool(v_cmp(r[0], v_i64(0LL)) == 0);
    if ((r[1]).i != 0)
    { goto BODY_B1; }
    else
    { goto BODY_B2; }
BODY_B1: ;
    r[2] = v_str("\133\135", 2u);
    { ktr_val_t _t0 = r[2]; bp[0] = _t0; goto BODY_B3; }
BODY_B2: ;
    r[3] = v_str("\133", 1u);
    r[4] = bf_n69(a0, v_i64(0LL), r[0], 0LL, 0);
    r[5] = v_str("\135", 1u);
    r[6] = op_scat(r[4], r[5]);
    r[7] = op_scat(r[3], r[6]);
    { ktr_val_t _t0 = r[7]; bp[0] = _t0; goto BODY_B3; }
BODY_B3: ;
    r[8] = bp[0];
    BODY_out = r[8]; goto BODY_EXIT;
BODY_EXIT: ;
      res = BODY_out; }
    return res;
}

ktr_val_t ktr_bsig0(ktr_val_t a0) { return bf_n44(a0); }
ktr_val_t ktr_bsig1(ktr_val_t a0) { return bf_n102(a0); }
ktr_val_t ktr_byte_of(ktr_val_t a0) { return bf_n90(a0); }
ktr_val_t ktr_bytes_cmp_at(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) { return bf_n47(a0, a1, a2, a3, 0LL, 0); }
ktr_val_t ktr_bytes_lt(ktr_val_t a0, ktr_val_t a1) { return bf_n99(a0, a1); }
ktr_val_t ktr_bytes_to_hex(ktr_val_t a0) { return bf_n94(a0); }
ktr_val_t ktr_ch32(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n46(a0, a1, a2); }
ktr_val_t ktr_check_all_edges(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n28(a0, a1, a2, 0LL, 0); }
ktr_val_t ktr_check_block_edges(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5) { return bf_n66(a0, a1, a2, a3, a4, a5, 0LL, 0); }
ktr_val_t ktr_check_entry_gate(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4) { return bf_n74(a0, a1, a2, a3, a4); }
ktr_val_t ktr_collect_back_preds(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5) { return bf_n96(a0, a1, a2, a3, a4, a5, 0LL, 0); }
ktr_val_t ktr_decode_aliases_loop(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7, ktr_val_t a8, ktr_val_t a9) { return bf_n6(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, 0LL, 0); }
ktr_val_t ktr_decode_blobs_loop(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5) { return bf_n75(a0, a1, a2, a3, a4, a5, 0LL, 0); }
ktr_val_t ktr_decode_blocks_loop(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7, ktr_val_t a8, ktr_val_t a9, ktr_val_t a10, ktr_val_t a11, ktr_val_t a12, ktr_val_t a13) { return bf_n52(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, 0LL, 0); }
ktr_val_t ktr_decode_call_target(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n83(a0, a1, a2); }
ktr_val_t ktr_decode_certs_loop(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4) { return bf_n12(a0, a1, a2, a3, a4, 0LL, 0); }
ktr_val_t ktr_decode_ins(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5) { return bf_n17(a0, a1, a2, a3, a4, a5); }
ktr_val_t ktr_decode_module(ktr_val_t a0, ktr_val_t a1) { return bf_n42(a0, a1); }
ktr_val_t ktr_decode_nodes_loop(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7, ktr_val_t a8, ktr_val_t a9, ktr_val_t a10, ktr_val_t a11, ktr_val_t a12) { return bf_n107(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, 0LL, 0); }
ktr_val_t ktr_decode_ops_loop(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7, ktr_val_t a8, ktr_val_t a9, ktr_val_t a10) { return bf_n22(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, 0LL, 0); }
ktr_val_t ktr_decode_region(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7) { return bf_n139(a0, a1, a2, a3, a4, a5, a6, a7); }
ktr_val_t ktr_decode_special_ins(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6) { return bf_n57(a0, a1, a2, a3, a4, a5, a6); }
ktr_val_t ktr_decode_strings_loop(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5) { return bf_n29(a0, a1, a2, a3, a4, a5, 0LL, 0); }
ktr_val_t ktr_decode_term_spec(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) { return bf_n105(a0, a1, a2, a3); }
ktr_val_t ktr_decode_type_arity(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n3(a0, a1, a2); }
ktr_val_t ktr_decode_types_loop(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5) { return bf_n8(a0, a1, a2, a3, a4, a5, 0LL, 0); }
ktr_val_t ktr_default_block(void) { return bf_n123(); }
ktr_val_t ktr_dfs_without_h(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4) { return bf_n86(a0, a1, a2, a3, a4, 0LL, 0); }
ktr_val_t ktr_digit_str(ktr_val_t a0) { return bf_n39(a0); }
ktr_val_t ktr_edges_have_target(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) { return bf_n34(a0, a1, a2, a3, 0LL, 0); }
ktr_val_t ktr_encode_utf8_cp(ktr_val_t a0) { return bf_n0(a0); }
ktr_val_t ktr_fixed_ins_arity(ktr_val_t a0) { return bf_n76(a0); }
ktr_val_t ktr_fmt_arg(ktr_val_t a0) { return bf_n143(a0); }
ktr_val_t ktr_fmt_args(ktr_val_t a0) { return bf_n61(a0); }
ktr_val_t ktr_fmt_args_body(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n138(a0, a1, a2, 0LL, 0); }
ktr_val_t ktr_fmt_edge(ktr_val_t a0) { return bf_n41(a0); }
ktr_val_t ktr_fmt_edges(ktr_val_t a0) { return bf_n125(a0); }
ktr_val_t ktr_fmt_edges_body(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n40(a0, a1, a2, 0LL, 0); }
ktr_val_t ktr_fmt_int_list(ktr_val_t a0) { return bf_n148(a0); }
ktr_val_t ktr_fmt_int_list_body(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n69(a0, a1, a2, 0LL, 0); }
ktr_val_t ktr_fmt_json_ints_body(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n135(a0, a1, a2, 0LL, 0); }
ktr_val_t ktr_fmt_opt_arg(ktr_val_t a0, ktr_val_t a1) { return bf_n100(a0, a1); }
ktr_val_t ktr_fmt_scc(ktr_val_t a0) { return bf_n32(a0); }
ktr_val_t ktr_fmt_scc_body(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n112(a0, a1, a2, 0LL, 0); }
ktr_val_t ktr_format_inspect(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4) { return bf_n54(a0, a1, a2, a3, a4); }
ktr_val_t ktr_format_int_args_json(ktr_val_t a0) { return bf_n49(a0); }
ktr_val_t ktr_format_receipts(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7, ktr_val_t a8, ktr_val_t a9) { return bf_n50(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9); }
ktr_val_t ktr_format_reject(ktr_val_t a0) { return bf_n110(a0); }
ktr_val_t ktr_format_run_json(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6) { return bf_n95(a0, a1, a2, a3, a4, a5, a6); }
ktr_val_t ktr_hex_byte(ktr_val_t a0) { return bf_n132(a0); }
ktr_val_t ktr_hex_nibble(ktr_val_t a0) { return bf_n63(a0); }
ktr_val_t ktr_hex_no_pad(ktr_val_t a0) { return bf_n111(a0, 0LL, 0); }
ktr_val_t ktr_hex_range(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n11(a0, a1, a2, 0LL, 0); }
ktr_val_t ktr_hex_val(ktr_val_t a0) { return bf_n4(a0); }
ktr_val_t ktr_hi32(ktr_val_t a0) { return bf_n5(a0); }
ktr_val_t ktr_is_compile_sig(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n146(a0, a1, a2); }
ktr_val_t ktr_is_json_ws(ktr_val_t a0) { return bf_n60(a0); }
ktr_val_t ktr_is_plain_ascii(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n51(a0, a1, a2, 0LL, 0); }
ktr_val_t ktr_itoa(ktr_val_t a0) { return bf_n2(a0); }
ktr_val_t ktr_join_chunks(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n122(a0, a1, a2, 0LL, 0); }
ktr_val_t ktr_join_str_list(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n19(a0, a1, a2, 0LL, 0); }
ktr_val_t ktr_json_escape_loop(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4) { return bf_n23(a0, a1, a2, a3, a4, 0LL, 0); }
ktr_val_t ktr_json_quote_str(ktr_val_t a0) { return bf_n98(a0); }
ktr_val_t ktr_lo32(ktr_val_t a0) { return bf_n80(a0); }
ktr_val_t ktr_maj32(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n33(a0, a1, a2); }
ktr_val_t ktr_map_param_tags(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4) { return bf_n62(a0, a1, a2, a3, a4, 0LL, 0); }
ktr_val_t ktr_op_name(ktr_val_t a0) { return bf_n26(a0); }
ktr_val_t ktr_pack2u32(ktr_val_t a0, ktr_val_t a1) { return bf_n117(a0, a1); }
ktr_val_t ktr_parse_and_validate_run_json(ktr_val_t a0) { return bf_n79(a0); }
ktr_val_t ktr_parse_i64_digits(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5) { return bf_n67(a0, a1, a2, a3, a4, a5, 0LL, 0); }
ktr_val_t ktr_parse_int_args_json(ktr_val_t a0) { return bf_n113(a0); }
ktr_val_t ktr_parse_int_list_elems(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) { return bf_n127(a0, a1, a2, a3, 0LL, 0); }
ktr_val_t ktr_parse_json_bool(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n129(a0, a1, a2); }
ktr_val_t ktr_parse_json_i64(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n16(a0, a1, a2); }
ktr_val_t ktr_parse_json_str(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n84(a0, a1, a2); }
ktr_val_t ktr_parse_json_str_loop(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) { return bf_n120(a0, a1, a2, a3, 0LL, 0); }
ktr_val_t ktr_parse_json_u64(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n72(a0, a1, a2); }
ktr_val_t ktr_parse_run_fields(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4) { return bf_n128(a0, a1, a2, a3, a4, 0LL, 0); }
ktr_val_t ktr_parse_u4_hex(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n1(a0, a1, a2); }
ktr_val_t ktr_parse_u64_digits(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4) { return bf_n27(a0, a1, a2, a3, a4, 0LL, 0); }
ktr_val_t ktr_pop_work(ktr_val_t a0, ktr_val_t a1) { return bf_n92(a0, a1); }
ktr_val_t ktr_populate_headers(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4) { return bf_n109(a0, a1, a2, a3, a4, 0LL, 0); }
ktr_val_t ktr_pos_itoa(ktr_val_t a0) { return bf_n36(a0, 0LL, 0); }
ktr_val_t ktr_pos_rem(ktr_val_t a0, ktr_val_t a1) { return bf_n136(a0, a1); }
ktr_val_t ktr_push_edge_targets(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) { return bf_n115(a0, a1, a2, a3, 0LL, 0); }
ktr_val_t ktr_region_name(ktr_val_t a0) { return bf_n43(a0); }
ktr_val_t ktr_rope_empty(void) { return bf_n118(); }
ktr_val_t ktr_rope_finish(ktr_val_t a0) { return bf_n37(a0); }
ktr_val_t ktr_rope_push(ktr_val_t a0, ktr_val_t a1) { return bf_n14(a0, a1); }
ktr_val_t ktr_rotr32(ktr_val_t a0, ktr_val_t a1) { return bf_n82(a0, a1); }
ktr_val_t ktr_rust_debug_str(ktr_val_t a0) { return bf_n25(a0); }
ktr_val_t ktr_rust_escape_loop(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4) { return bf_n114(a0, a1, a2, a3, a4, 0LL, 0); }
ktr_val_t ktr_sha256_block(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5, ktr_val_t a6, ktr_val_t a7, ktr_val_t a8, ktr_val_t a9, ktr_val_t a10, ktr_val_t a11) { return bf_n126(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11); }
ktr_val_t ktr_sha256_bytes(ktr_val_t a0) { return bf_n65(a0); }
ktr_val_t ktr_sha256_expand(ktr_val_t a0, ktr_val_t a1) { return bf_n103(a0, a1, 0LL, 0); }
ktr_val_t ktr_sha256_hex(ktr_val_t a0) { return bf_n55(a0); }
ktr_val_t ktr_sha256_init(void) { return bf_n142(); }
ktr_val_t ktr_sha256_k(ktr_val_t a0) { return bf_n71(a0); }
ktr_val_t ktr_sha256_loop(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4) { return bf_n130(a0, a1, a2, a3, a4, 0LL, 0); }
ktr_val_t ktr_sha256_pad_byte(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) { return bf_n7(a0, a1, a2, a3); }
ktr_val_t ktr_sha256_pad_pair(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) { return bf_n38(a0, a1, a2, a3); }
ktr_val_t ktr_sha256_pad_u32(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) { return bf_n124(a0, a1, a2, a3); }
ktr_val_t ktr_sha256_rounds(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4, ktr_val_t a5) { return bf_n89(a0, a1, a2, a3, a4, a5, 0LL, 0); }
ktr_val_t ktr_sha256_run(ktr_val_t a0) { return bf_n87(a0); }
ktr_val_t ktr_sha256_state_to_bytes(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) { return bf_n91(a0, a1, a2, a3); }
ktr_val_t ktr_sha256_state_to_hex(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) { return bf_n93(a0, a1, a2, a3); }
ktr_val_t ktr_skip_mock_pairs(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4) { return bf_n53(a0, a1, a2, a3, a4, 0LL, 0); }
ktr_val_t ktr_skip_mock_pairs_inner(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4) { return bf_n59(a0, a1, a2, a3, a4, 0LL, 0); }
ktr_val_t ktr_skip_mock_u64s(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n68(a0, a1, a2, 0LL, 0); }
ktr_val_t ktr_skip_n_types(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) { return bf_n140(a0, a1, a2, a3, 0LL, 0); }
ktr_val_t ktr_skip_ws(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n141(a0, a1, a2, 0LL, 0); }
ktr_val_t ktr_sleb_step(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) { return bf_n108(a0, a1, a2, a3, 0LL, 0); }
ktr_val_t ktr_slice_int_list(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) { return bf_n101(a0, a1, a2, a3, 0LL, 0); }
ktr_val_t ktr_ssig0(ktr_val_t a0) { return bf_n30(a0); }
ktr_val_t ktr_ssig1(ktr_val_t a0) { return bf_n77(a0); }
ktr_val_t ktr_str_lt(ktr_val_t a0, ktr_val_t a1) { return bf_n31(a0, a1); }
ktr_val_t ktr_take_arg(ktr_val_t a0, ktr_val_t a1) { return bf_n85(a0, a1); }
ktr_val_t ktr_take_args_vec(ktr_val_t a0, ktr_val_t a1) { return bf_n15(a0, a1); }
ktr_val_t ktr_take_bit(ktr_val_t a0, ktr_val_t a1) { return bf_n18(a0, a1); }
ktr_val_t ktr_take_count(ktr_val_t a0, ktr_val_t a1) { return bf_n81(a0, a1); }
ktr_val_t ktr_take_edge(ktr_val_t a0, ktr_val_t a1) { return bf_n64(a0, a1); }
ktr_val_t ktr_take_id(ktr_val_t a0, ktr_val_t a1) { return bf_n56(a0, a1); }
ktr_val_t ktr_take_index(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n24(a0, a1, a2); }
ktr_val_t ktr_take_n_args(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) { return bf_n45(a0, a1, a2, a3, 0LL, 0); }
ktr_val_t ktr_take_n_edges(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) { return bf_n58(a0, a1, a2, a3, 0LL, 0); }
ktr_val_t ktr_take_n_ids(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) { return bf_n97(a0, a1, a2, a3, 0LL, 0); }
ktr_val_t ktr_take_n_types(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3, ktr_val_t a4) { return bf_n78(a0, a1, a2, a3, a4, 0LL, 0); }
ktr_val_t ktr_take_raw(ktr_val_t a0, ktr_val_t a1) { return bf_n121(a0, a1); }
ktr_val_t ktr_take_sleb(ktr_val_t a0, ktr_val_t a1) { return bf_n144(a0, a1); }
ktr_val_t ktr_take_slice(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n137(a0, a1, a2); }
ktr_val_t ktr_take_u8(ktr_val_t a0, ktr_val_t a1) { return bf_n21(a0, a1); }
ktr_val_t ktr_take_uleb(ktr_val_t a0, ktr_val_t a1) { return bf_n104(a0, a1); }
ktr_val_t ktr_take_word(ktr_val_t a0, ktr_val_t a1) { return bf_n134(a0, a1); }
ktr_val_t ktr_term_name(ktr_val_t a0) { return bf_n88(a0); }
ktr_val_t ktr_u32_to_be4(ktr_val_t a0) { return bf_n145(a0); }
ktr_val_t ktr_u32_to_hex8(ktr_val_t a0) { return bf_n116(a0); }
ktr_val_t ktr_u32add(ktr_val_t a0, ktr_val_t a1) { return bf_n48(a0, a1); }
ktr_val_t ktr_u64_lt(ktr_val_t a0, ktr_val_t a1) { return bf_n35(a0, a1); }
ktr_val_t ktr_u64_to_str(ktr_val_t a0) { return bf_n10(a0); }
ktr_val_t ktr_u8_at(ktr_val_t a0, ktr_val_t a1) { return bf_n106(a0, a1); }
ktr_val_t ktr_uleb_step(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2, ktr_val_t a3) { return bf_n9(a0, a1, a2, a3, 0LL, 0); }
ktr_val_t ktr_utf8_char_at(ktr_val_t a0, ktr_val_t a1) { return bf_n147(a0, a1); }
ktr_val_t ktr_vm_check_decrease(ktr_val_t a0, ktr_val_t a1) { return bf_n13(a0, a1); }
ktr_val_t ktr_vm_contract_limit(ktr_val_t a0) { return bf_n119(a0); }
ktr_val_t ktr_vm_int_err(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n20(a0, a1, a2); }
ktr_val_t ktr_vm_int_val(ktr_val_t a0, ktr_val_t a1, ktr_val_t a2) { return bf_n70(a0, a1, a2); }

int ktr_run_self_tests(void) {
    ktr_arena_reset(); (void)bf_n73();
    ktr_arena_reset(); (void)bf_n131();
    ktr_arena_reset(); (void)bf_n133();
    ktr_arena_reset();
    return 3;
}
