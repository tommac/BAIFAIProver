"""Check a full text edition against the raw record and this version of the rulebook."""
import argparse
from itertools import zip_longest
import json
from pathlib import Path
import re

import correspondence as wire
import passes
import printing


def check(condition, message):
    if not condition:
        raise ValueError(message)


def pages(root, key, title):
    path = root/(key+'.txt')
    check(path.is_file() and not path.is_symlink(), 'missing or unsafe '+key)
    chunks = path.read_bytes().split(b'\f')
    for page, raw in enumerate(chunks, 1):
        header, sep, body = raw.partition(b'\n\n')
        expected = f'BAIFAIProver   |   {key}   |   {title}   |   page {page}'.encode()
        check(sep and header == expected, f'page header in {key} / {page}')
        count = body.count(b'\n')
        check(body.endswith(b'\n') and 1 <= count <= 53 and (page == len(chunks) or count == 53),
              f'page length in {key} / {page}')
        yield body


def read_dump(root, key, title):
    data = bytearray()
    for body in pages(root, key, title):
        for line in body.splitlines():
            check(int(line[:8]) == len(data), f'offset in {key}')
            data.extend(bytes.fromhex(line[10:81].decode('ascii')))
    return bytes(data)


def unescape(data):
    raw = data.replace(b'\n  + ', b'')
    if b'\\' in raw:
        check(not re.search(rb'\\(?!x[0-9a-f]{2})', raw), 'invalid trace escape')
        raw = re.sub(rb'\\x([0-9a-f]{2})', lambda m: bytes([int(m[1],16)]), raw)
    return raw


def audit(rec, dest, source=None, archive=None):
    result = json.loads((rec/'result.json').read_bytes())
    config = json.loads((rec/'run.json').read_bytes())
    contents = dest/'CONTENTS.txt'
    check(contents.is_file() and not contents.is_symlink(), 'incomplete edition')
    if (dest/'07-history.txt').exists() and not archive:
        raise ValueError('supply --history to check the included development ledger')
    program = (rec/'compiler.bf').read_bytes()
    printed = read_dump(dest, '02-source', 'Compiler source')
    if source:
        check(printed == source.read_bytes(), 'compiler source differs')
    wire.verify(printed, program)
    dumps = {'02-config':'run.json', '02-program':'compiler.bf', '02-input':'input',
             '05-result':'result.json'}
    outputs = [name for name in ('output.bf','output.bin') if (rec/name).exists()]
    check(len(outputs) == int(result['output_bytes'] is not None), 'unexpected or missing output')
    if outputs:
        dumps['05-bytes'] = outputs[0]
    inventory = {'CONTENTS.txt'}
    index = []

    def add(key, title, count):
        index.append(f'{key:15} {count:8d} pages   {title}')
        inventory.add(key+'.txt')

    def compare(parts):
        # Compare prose and listings to the same edition of the companion.
        # Decode the actual printed hex independently of the layout code.
        for key, title, lines in parts:
            raw = list(pages(dest, key, title))
            add(key, title, len(raw))
            actual = b''.join(raw).decode('ascii').splitlines()
            for i, (a, b) in enumerate(zip_longest(actual, lines), 1):
                check(a == b, f'{key} differs at line {i}')
            if key in dumps:
                check(read_dump(dest, key, title) == (rec/dumps[key]).read_bytes(), key+' bytes differ')

    compare(printing.front(rec, printed))
    scan = passes.Passes(rec)
    suffix = '.txt.zst' if config['compress'] else '.txt'
    volumes = result['volumes']
    check({p.name for p in (rec/'trace').iterdir()} == {f'{k:06}'+suffix for k in range(1,volumes+1)},
          'record volume set differs')
    n = 0
    for k in range(1, volumes+1):
        key = f'04-{k:06}'
        last = min(k*500000,result['rows'])
        title = f'Execution rows {n+1} to {last}'
        raw = list(pages(dest, key, title))
        add(key, title, len(raw))
        actual = unescape(b''.join(raw))
        expected = passes.read_volume(rec/'trace'/(f'{k:06}'+suffix))
        check(actual == expected, key+' trace mismatch')
        check(actual.startswith(f'{n+1} '.encode()), key+' start row')
        n += actual.count(b'\n')
        check(n == last and actual.rstrip().rsplit(b'\n',1)[-1].startswith(f'{n} '.encode()), key+' last row')
        scan.feed(expected)
    check(n == result['rows'], 'wrong row count')
    compare(printing.back(rec, archive, scan.text()))
    check(inventory == {p.name for p in dest.iterdir()}, 'unexpected or missing paper files')
    expected = '\n'.join(['BAIFAIProver    /    Contents','',*printing.notes(result,None,archive),'',*index,''])
    check(contents.read_bytes() == expected.encode('utf-8'), 'contents or page totals differ')
    print(f'All {n:,} trace rows match the record. Checked the byte tables, receipts, index and all sections.')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('record',type=Path)
    p.add_argument('edition',type=Path)
    p.add_argument('--compiler-source',type=Path)
    p.add_argument('--history',type=Path,help='required if the edition includes a development ledger')
    a=p.parse_args()
    try:
        audit(a.record,a.edition,a.compiler_source,a.history)
    except (ValueError,OSError,KeyError) as e:
        p.exit(1,f'check_paper: {e}\n')
