#!/usr/bin/env python3
"""Independent, standard-library-only BAIFAI v2 wire-to-binary reconstruction.

Supported profile: named JSON declarations, optionally with type_pool, no genes
or certificates, no tied recursive fingerprints or numeric call_scc. Reject
duplicate keys, duplicate node identities and unsupported fields. This computes
contents and layout from the source alone. It does not type-check, prove safety,
execute code, or infer that a particular compiler produced the supplied bytes.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
import sys
from textwrap import wrap

REGIONS = ('dec', 'pre', 'post', 'body')
EFFECTS = ('diverge', 'io.out', 'fs.read', 'clock', 'rand', 'net')
TYPES = dict(unit=0, bool=1, i64=2, bytes=3, str=4, tuple=16, sum=17, list=18, map=19)
# Per-op argument format: o operand, n index, t type, s string, h hex bytes,
# c call target, * length-prefixed tail of operands.
OPS = {
    'const_str': (0x01, 's'), 'const_bytes': (0x02, 'h'), 'copy': (0x03, 'o'),
    'add': (0x10, 'oo'), 'sub': (0x11, 'oo'), 'mul': (0x12, 'oo'),
    'div': (0x13, 'oo'), 'mod': (0x14, 'oo'), 'neg': (0x15, 'o'),
    'wadd': (0x16, 'oo'), 'wsub': (0x17, 'oo'), 'wmul': (0x18, 'oo'),
    'bit_and': (0x19, 'oo'), 'bit_or': (0x1a, 'oo'), 'bit_xor': (0x1b, 'oo'),
    'shl': (0x1c, 'oo'), 'shr': (0x1d, 'oo'), 'ushr': (0x1e, 'oo'),
    'eq': (0x20, 'oo'), 'ne': (0x21, 'oo'), 'lt': (0x22, 'oo'), 'le': (0x23, 'oo'),
    'gt': (0x24, 'oo'), 'ge': (0x25, 'oo'), 'not': (0x26, 'o'),
    'and': (0x27, 'oo'), 'or': (0x28, 'oo'), 'sel': (0x29, 'ooo'),
    'tup': (0x30, '*'), 'proj': (0x31, 'no'), 'inj': (0x32, 'nto'),
    'str_len': (0x40, 'o'), 'bytes_len': (0x41, 'o'), 'str_concat': (0x42, 'oo'),
    'bytes_concat': (0x43, 'oo'), 'str_slice': (0x44, 'ooo'),
    'bytes_slice': (0x45, 'ooo'), 'byte_at': (0x46, 'oo'),
    'str_to_bytes': (0x47, 'o'), 'bytes_to_str': (0x48, 'o'),
    'list_new': (0x50, 't'), 'list_of': (0x51, 't*'), 'list_len': (0x52, 'o'),
    'list_push': (0x53, 'oo'), 'list_get': (0x54, 'oo'), 'list_set': (0x55, 'ooo'),
    'map_new': (0x56, 'tt'), 'map_len': (0x57, 'o'), 'map_get': (0x58, 'oo'),
    'map_put': (0x59, 'ooo'), 'map_del': (0x5a, 'oo'), 'map_keys': (0x5b, 'o'),
    'call': (0x60, 'c*'), 'call_self': (0x60, '*'), 'emit': (0x70, 'o'),
    'clock_now': (0x71, ''), 'rand_i64': (0x72, ''), 'fs_read': (0x73, 'o'),
    'net_call': (0x74, 'oo'), 'assert': (0x78, 'o'), 'hole': (0x7f, 'nt*'),
}


def require(ok, message):
    if not ok:
        raise ValueError(message)


def obj(pairs):
    result = dict(pairs)
    require(len(result) == len(pairs), 'duplicate JSON key')
    return result


def fields(data, allowed):
    require(isinstance(data, dict), 'expected object')
    extra = set(data) - set(allowed.split())
    require(not extra, f'unsupported fields {sorted(extra)}')


def array(xs):
    require(type(xs) is list, 'expected array')
    return xs


def show(x):
    return json.dumps(x, separators=(',', ':'), sort_keys=True)


def sha(b):
    return hashlib.sha256(b).digest()


def raw_hex(s):
    require(re.fullmatch(r'(?:[0-9a-fA-F]{2})*', s), 'invalid hex')
    return bytes.fromhex(s)


def byte(n):
    return bytes((n,))


def u32(n):
    require(type(n) is int and 0 <= n < 2**32, 'expected u32')
    return n.to_bytes(4, 'little')


def i64(n):
    require(type(n) is int and -2**63 <= n < 2**63, 'expected i64')
    return n.to_bytes(8, 'little', signed=True)


def leb(n, signed=False):
    if signed:
        i64(n)
    else:
        u32(n)
    out = bytearray()
    while not (-64 <= n < 64 if signed else n < 128):
        out.append((n & 127) | 128)
        n >>= 7
    out.append(n & 127)
    return bytes(out)


def framed(data, count=u32):
    return count(len(data)) + data


def vector(xs, encode, count=u32):
    return count(len(xs)) + b''.join(encode(x) for x in xs)


def type_tree(t, pool):
    """An immutable tree. Pool references expand only at type positions."""
    if type(t) is int:
        require(0 <= t < len(pool), 'invalid type_pool index')
        return pool[t]
    if isinstance(t, str):
        require(t in ('unit', 'bool', 'i64', 'bytes', 'str'), 'invalid scalar type')
        return (t,)
    fields(t, 'list tuple sum map')
    (kind, args), = t.items()
    children = [args] if kind == 'list' else array(args)
    if kind == 'tuple' and not children:
        return ('unit',)
    if kind == 'map':
        require(len(children) == 2, 'map arity')
    if kind == 'sum':
        require(2 <= len(children) <= 255, 'sum arity')
    return (kind,) + tuple(type_tree(x, pool) for x in children)


def components(edges):
    """Yield strongly connected components in dependency order (Tarjan)."""
    indices, low, stack, active = {}, {}, [], set()

    def visit(v):
        indices[v] = low[v] = len(indices)
        stack.append(v)
        active.add(v)
        for w in sorted(edges[v]):
            if w not in indices:
                yield from visit(w)
                low[v] = min(low[v], low[w])
            elif w in active:
                low[v] = min(low[v], indices[w])
        if low[v] == indices[v]:
            group = []
            while v in active:
                w = stack.pop()
                active.remove(w)
                group.append(w)
            yield group

    for name in sorted(edges):
        if name not in indices:
            yield from visit(name)


def instructions(node):
    for region in REGIONS:
        if region in node:
            fields(node[region], 'b')
            for block in array(node[region]['b']):
                fields(block, 'p i t loop inv dec')
                yield from array(block['i'])


class Reconstruction:
    """Serialize twice: structural bytes for IDs, then pooled binary for the file."""

    def __init__(self, source):
        self.root = r = json.loads(source.decode('utf-8'), object_pairs_hook=obj)
        fields(r, 'ir_version name partial program_id declarations aliases type_pool')
        require(r['ir_version'] == 2 and type(r['ir_version']) is int, 'expected IR v2')
        self.pool = [type_tree(t, ()) for t in array(r.get('type_pool', []))]
        self.nodes, self.indices, edges = {}, {}, {}
        self.partial = False
        self.targets = set()
        for j, node in enumerate(array(r['declarations'])):
            fields(node, 'bind node_id k in out eff body dec pre post mocks')
            name = node['bind']
            require(type(name) is str and name and name not in self.nodes, 'bad or duplicate bind')
            self.nodes[name] = node
            self.indices[name] = j
            edges[name] = set()
            for ins in instructions(node):
                array(ins)
                if ins[1] == 'hole':
                    self.partial = True
                if ins[1] == 'call' and ins[2].startswith('@') and ins[2] != '@self':
                    edges[name].add(ins[2][1:])
        require(r.get('partial', self.partial) is self.partial, 'partial flag mismatch')
        self.strings, self.blobs, self.types = {}, {}, {}
        self.ids, self.groups = {}, {}
        self.structural = True
        self.n = u32
        for group in components(edges):
            self.identify(group)
        require(len(set(self.ids.values())) == len(self.ids), 'duplicate node identity')
        self.order = sorted(self.nodes, key=self.ids.get)
        all_ids = set(self.ids.values())
        require(self.targets <= all_ids, 'unresolved #call target')
        self.aliases = dict(self.ids)
        for name, ref in r.get('aliases', {}).items():
            if ref.startswith('@'):
                target = self.ids[ref[1:]]
            else:
                require(ref.startswith('#'), 'invalid alias')
                target = raw_hex(ref[1:])
            require(target in all_ids and self.aliases.setdefault(name, target) == target,
                    f'inconsistent alias {name!r}')
        self.aliases = dict(sorted(self.aliases.items()))
        self.program_id = sha(b'BAIFAI2:PROGRAM\0' + vector(self.order, self.ids.get)
                              + vector(self.aliases, lambda a: framed(a.encode()) + self.aliases[a])).hex()
        require(r.get('program_id', self.program_id) == self.program_id, 'program_id mismatch')
        self.strings = {s: i for i, s in enumerate(sorted(self.strings.keys() | self.aliases.keys()))}
        self.blobs = {b: i for i, b in enumerate(sorted(self.blobs))}
        self.structural = False
        self.n = leb

    def identify(self, group):
        def structure(name, positions):
            return b'BAIFAI2:STRUCT\0' + b''.join(b for _, b in self.node(name, positions))

        if len(group) == 1:
            name = group[0]
            self.groups[name] = []
            self.ids[name] = sha(b'BAIFAI2:NODE\0' + structure(name, {}))
        else:
            neutral = dict.fromkeys(group, 0)
            keys = {k: structure(k, neutral) for k in group}
            require(len(set(keys.values())) == len(group), 'tied SCC fingerprints outside profile')
            ordered = sorted(group, key=keys.get)
            positions = {k: i for i, k in enumerate(ordered)}
            group_id = sha(b'BAIFAI2:SCC\0' + vector(ordered, lambda k: framed(structure(k, positions))))
            for name, i in positions.items():
                self.groups[name] = ordered
                self.ids[name] = sha(b'BAIFAI2:SCC_MEMBER\0' + group_id + u32(i))
        for name in group:
            node_id = self.ids[name].hex()
            require(self.nodes[name].get('node_id', node_id) == node_id, f'node_id mismatch for {name!r}')

    def literal(self, value, blob=False):
        pool = self.blobs if blob else self.strings
        if self.structural:
            pool[value] = None
            return framed(value if blob else value.encode())
        return leb(pool[value])

    def encode_type(self, tree):
        kind, *children = tree
        item = byte(TYPES[kind])
        if kind in ('tuple', 'sum'):
            item += self.n(len(children))
        item += b''.join(self.encode_type(child) for child in children)
        if self.structural:
            return item
        index, _ = self.types.setdefault(tree, (len(self.types), item))
        return leb(index)

    def ty(self, t):
        return self.encode_type(type_tree(t, self.pool))

    def operand(self, x):
        if x is None:
            return b'\x00'
        if type(x) is bool:
            return b'\x01' + byte(x) if self.structural else byte(1 + x)
        if type(x) is int:
            return b'\x02' + i64(x) if self.structural else b'\x03' + leb(x, True)
        delta = 0 if self.structural else 1
        if x == '$ret':
            return byte(4 + delta)
        require(re.fullmatch(r'[$^%][0-9]+', x), 'invalid operand')
        tag = {'$': 3, '^': 5, '%': 6}[x[0]]
        index = int(x[1:])
        return byte(tag + delta) + self.n(self.reg[index] if x[0] == '%' else index)

    def call(self, ref):
        if ref.startswith('#'):
            target = raw_hex(ref[1:])
            require(len(target) == 32, 'call target length')
            self.targets.add(target)
            return b'\x00' + target
        require(ref.startswith('@'), 'expected # or @ call target')
        name = ref[1:]
        if name in ('self', self.current):
            return b'\x01'
        if name in self.positions:
            return b'\x02' + self.n(self.positions[name])
        return b'\x00' + self.ids[name]

    def inst(self, ins):
        dest, op, *args = ins
        code, fmt = OPS[op]
        out = self.n(self.reg[dest]) + byte(code)
        if op == 'call_self':
            out += b'\x01'
        enc = {'s': self.literal, 'h': lambda s: self.literal(raw_hex(s), True),
               'n': self.n, 't': self.ty, 'o': self.operand, 'c': self.call}
        for i, key in enumerate(fmt):
            if key == '*':
                return out + vector(args[i:], self.operand, self.n)
            out += enc[key](args[i])
        require(len(args) == len(fmt), f'wrong arity for {op}')
        return out

    def term(self, term):
        def branch(target):
            block, *args = array(target)
            return self.n(block) + vector(args, self.operand, self.n)

        op, *args = array(term)
        code = ('ret', 'jmp', 'br', 'match', 'trap').index(op)
        require(len(args) == (1, 1, 3, 2, 1)[code], 'terminator arity')
        if op == 'trap':
            return byte(code) + self.literal(args[0])
        if op == 'jmp':
            return byte(code) + branch(args[0])
        out = byte(code) + self.operand(args[0])
        if op == 'br':
            out += branch(args[1]) + branch(args[2])
        if op == 'match':
            out += vector(array(args[1]), branch, self.n)
        return out

    def mocks(self, m):
        fields(m, 'clock rand fs net')
        present = any(key in m for key in ('clock', 'rand')) or bool(m.get('fs') or m.get('net'))
        out = b'' if self.structural else byte(present)
        if not present and not self.structural:
            return out
        for key in ('clock', 'rand'):
            out += byte(key in m)
            if key in m:
                out += vector(array(m[key]), i64, self.n)
        for key in ('fs', 'net'):
            values = m.get(key, {})
            require(isinstance(values, dict), 'expected mock object')
            out += self.n(len(values))
            for path, s in sorted(values.items()):
                data = raw_hex(s[4:]) if s.startswith('hex:') else s.encode()
                out += self.literal(path) + self.literal(data, True)
        return out

    def node(self, name, positions):
        self.current, self.positions = name, positions
        d = self.nodes[name]
        effects = array(d.get('eff', []))
        require(len(effects) == len(set(effects)), 'duplicate effect')
        header = byte(('fn', 'test').index(d['k']))
        header += vector(array(d.get('in', [])), self.ty, self.n) + self.ty(d['out'])
        header += byte(sum(1 << EFFECTS.index(e) for e in effects))
        if not self.structural:
            header += vector(self.groups[name], self.ids.get, leb)
        yield 'signature, effects and SCC members', header
        for region in REGIONS:
            if region not in d:
                yield f'{region} absent', b'\x00'
                continue
            blocks = d[region]['b']
            yield f'{region}.b length {len(blocks)}', b'\x01' + self.n(len(blocks))
            self.reg = {}
            for b in blocks:
                for ins in b['i']:
                    u32(ins[0])
                    require(ins[0] not in self.reg, 'duplicate register')
                    self.reg[ins[0]] = len(self.reg)
            for j, b in enumerate(blocks):
                prefix = f'{region}.b[{j}]'
                data = vector(array(b.get('p', [])), self.ty, self.n)
                loop = b.get('loop', False)
                require(type(loop) is bool, 'loop flag')
                flags = loop + 2 * ('inv' in b) + 4 * ('dec' in b)
                data += byte(loop if self.structural else flags)
                for key in ('inv', 'dec'):
                    if self.structural:
                        data += byte(key in b)
                    if key in b:
                        data += self.operand(b[key])
                yield f'{prefix} params, flags, annotations, count', data + self.n(len(b['i']))
                for k, ins in enumerate(b['i']):
                    label = '' if self.structural else f'{prefix}.i[{k}] {show(ins)}'
                    yield label, self.inst(ins)
                yield f'{prefix}.t {show(b["t"])}', self.term(b['t'])
        yield 'mocks', self.mocks(d.get('mocks', {}))

    def rows(self):
        # Serialize nodes in ID order first to intern types, children before parents.
        nodes = []
        for name in self.order:
            positions = {k: i for i, k in enumerate(self.groups[name])}
            body = list(self.node(name, positions))
            length = sum(len(b) for _, b in body)
            label = f'declarations[{self.indices[name]}] {show(name)} node_id and body size {length}'
            nodes.append((label, self.ids[name] + u32(length)))
            nodes.extend(body)
        payload = [('ir_version', u32(2)), (f'name {show(self.root["name"])}', framed(self.root['name'].encode(), leb))]
        for label, entries in [
            ('type', [(show(tree), b) for tree, (_, b) in self.types.items()]),
            ('string', [(show(s), framed(s.encode(), leb)) for s in self.strings]),
            ('blob', [(f'{len(b)} bytes', framed(b, leb)) for b in self.blobs]),
        ]:
            payload.append((f'{label} count {len(entries)}', leb(len(entries))))
            payload.extend((f'{label}[{i}] {description}', data) for i, (description, data) in enumerate(entries))
        payload.append((f'node count {len(self.order)}', leb(len(self.order))))
        payload.extend(nodes)
        payload.append((f'alias count {len(self.aliases)}', leb(len(self.aliases))))
        for name, target in self.aliases.items():
            payload.append((f'alias {show(name)}', leb(self.strings[name]) + target))
        data = b''.join(blob for _, blob in payload)
        require(len(data) + 48 <= 64 * 1024 * 1024, 'module exceeds size limit')
        return [('magic and version', b'BAIFAI\0\x02'),
                (f'partial={self.partial}, no certificates, reserved=0', u32(int(self.partial))),
                ('payload length', u32(len(data))), ('payload SHA-256', sha(data))] + payload


def reconstruct(source):
    try:
        model = Reconstruction(source)
        rows = model.rows()
    except (AttributeError, KeyError, TypeError, IndexError, RecursionError, OverflowError) as e:
        raise ValueError(f'unsupported or malformed wire JSON: {e}') from e
    return model, rows


def encode(source):
    """Produce the expected binary from source alone. No execution or safety checks."""
    _, rows = reconstruct(source)
    return b''.join(data for _, data in rows)


def verify(source, binary):
    """Accept only full byte equality. Return the source model and its byte spans."""
    model, rows = reconstruct(source)
    offset = 0
    checksum_error = None
    for label, piece in rows:
        observed = binary[offset:offset + len(piece)]
        if observed != piece:
            i = next((j for j, pair in enumerate(zip(piece, observed)) if pair[0] != pair[1]), len(observed))
            got = observed[i:i + 1].hex() or 'EOF'
            message = f'byte {offset+i} ({label[:120]}): expected {piece[i]:02x}, got {got}'
            if offset != 16:
                raise ValueError(message)
            # Prefer a specific offending field to the derived checksum difference.
            checksum_error = message
        offset += len(piece)
    require(offset == len(binary), f'unexpected trailing bytes at {offset}')
    require(checksum_error is None, checksum_error)
    return model, rows


def report(source, binary):
    return render(source, binary, *verify(source, binary), compared=True)


def render(source, binary, model, rows, compared):
    result = 'match exactly' if compared else 'generated from source only'
    lines = [
        'BAIFAI v2  |  Source and binary correspondence',
        'Source SHA-256  ' + sha(source).hex(),
        'Binary SHA-256  ' + sha(binary).hex(),
        'Program ID      ' + model.program_id,
        f'{len(binary)} bytes {result}. {len(model.order)} nodes and {len(model.aliases)} aliases.',
        f'{len(model.types)} types, {len(model.strings)} strings, {len(model.blobs)} blobs.',
        '',
        'Reconstructed from the supplied wire JSON, including the node IDs and layout.',
        'This checks representation only. It establishes no type, safety, execution,',
        'compiler provenance or general compiler correctness claim.',
        '',
        'Reading the ledger',
        '  Decimal ranges include the first offset and exclude the second. Indices',
        '  start at zero. A region path is relative to the last declarations entry.',
        '  Concatenate the indented hexadecimal rows to recover the entire binary.',
        '  Every byte appears once. A source entry may span multiple hex rows.',
        '  Counts and indices use unsigned LEB128. Integer operands use signed LEB128.',
        '  Header size and node sizes use little-endian u32. Node IDs are 32 bytes.',
        '  Types are trees [constructor, child, ...]. Children enter the pool first.',
        '  Each region numbers SSA destinations from zero in declaration order.',
        '  A recursive component lists its members in neutral structure order.',
        '',
        'Node directory  |  [start, end)  declaration index  bind',
    ]
    offset = 0
    for label, data in rows:
        if label.startswith('declarations['):
            desc, size = label.rsplit(' node_id and body size ', 1)
            lines.append(f'{offset:08d}..{offset + len(data) + int(size):08d}  {desc}')
        offset += len(data)
    lines += ['', 'Byte ledger  |  [start, end)  field or source path', '']
    offset = 0
    for label, data in rows:
        if label.startswith('declarations['):
            lines.append('')
        lines.extend(wrap(label, width=96, initial_indent=f'{offset:08d}..{offset + len(data):08d}  ',
                          subsequent_indent=' ' * 20, replace_whitespace=False, drop_whitespace=False))
        lines.extend('    ' + data[i:i+32].hex() for i in range(0, len(data), 32))
        offset += len(data)
    return '\n'.join(lines) + '\n'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('binary', type=Path, nargs='?', help='compare with this existing binary')
    parser.add_argument('--emit', type=Path, help='generate the binary from source alone')
    parser.add_argument('--out', type=Path, help='write the complete text ledger here (default stdout)')
    args = parser.parse_args()
    if (args.emit is None) == (args.binary is None):
        parser.error('specify either BINARY or --emit OUTPUT_BINARY')
    try:
        inputs = [args.source] + ([args.binary] if args.binary else [])
        for dest in (args.emit, args.out):
            if dest is None:
                continue
            for p in inputs:
                if dest.resolve() == p.resolve() or (dest.exists() and p.exists() and dest.samefile(p)):
                    raise ValueError('output must be distinct from inputs and other outputs')
            inputs.append(dest)
        source = args.source.read_bytes()
        if args.emit:
            model, rows = reconstruct(source)
            binary = b''.join(data for _, data in rows)
            text = render(source, binary, model, rows, compared=False)
            args.emit.write_bytes(binary)
        else:
            text = report(source, args.binary.read_bytes())
        if args.out is None:
            sys.stdout.write(text)
        else:
            args.out.write_text(text, encoding='utf-8')
            print(text.splitlines()[4])
    except (ValueError, OSError) as e:
        parser.exit(1, f'correspondence check failed: {e}\n')


if __name__ == '__main__':
    main()
