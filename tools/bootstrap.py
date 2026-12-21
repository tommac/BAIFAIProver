"""Reconstruct and record compiler generations without executing the Rust host."""
from pathlib import Path
import json
import os
import shutil
import subprocess

import correspondence as wire

BASELINE = '92054d7585a73d4b097bd2fd422bffffcf3c63d6'
CURRENT = 'c3716bd3fb1e9a69dfb2fb1a3dcb9ed0d79c6f92'
SEED = 'examples/selfhost.bf'
OLD = 'examples/selfhost.wire.json'
NEW = 'compiler/compiler.bf2.json'
CORPUS = ['core', 'io', 'holes', 'raytracer']


def git(repo, *args):
    return subprocess.check_output(['git', '--no-optional-locks', '-C', str(repo), *args])


def revision(repo, name):
    return git(repo, 'rev-parse', '--verify', '--end-of-options', name + '^{commit}').decode().strip()


def expand(source):
    """Bridge the previous compiler to pooled type syntax. Only visit type positions."""
    root = json.loads(source, object_pairs_hook=wire.obj)
    pool = root.pop('type_pool', [])

    def ty(x):
        if type(x) is int:
            wire.require(0 <= x < len(pool), 'type index')
            return pool[x]
        if type(x) is dict:
            return {k: ty(v) if k == 'list' else [ty(i) for i in v] for k, v in x.items()}
        return x

    positions = {'inj': [3], 'hole': [3], 'list_new': [2], 'list_of': [2], 'map_new': [2, 3]}
    for d in root['declarations']:
        d['in'] = [ty(x) for x in d['in']]
        d['out'] = ty(d['out'])
        for name in wire.REGIONS:
            for block in d.get(name, {}).get('b', []):
                block['p'] = [ty(x) for x in block['p']]
                for inst in block['i']:
                    for i in positions.get(inst[1], []):
                        inst[i] = ty(inst[i])
    out = json.dumps(root, ensure_ascii=False, sort_keys=True, separators=(',', ':')).encode()
    wire.require(wire.encode(out) == wire.encode(source), 'expansion changed binary')
    return out


def pinned(repo, rev):
    paths = set(git(repo, 'ls-tree', '-r', '--name-only', rev).decode().splitlines())
    if SEED not in paths:
        raise ValueError('this revision predates self-hosting; record source history separately')
    files = {'seed.bf': SEED, 'seed.json': OLD}
    if NEW in paths:
        files['source.json'] = NEW
    for ex in CORPUS:
        files[ex+'.json'] = 'examples/'+ex+'.wire.json'
        files[ex+'.bf'] = 'examples/'+ex+'.bf'
    return {dest: git(repo, 'show', rev + ':' + src) for dest, src in files.items()}


def bundled(edition):
    """Reproduce the same inputs from a companion checkout with no BAIFAI Git history."""
    root = Path(__file__).resolve().parents[1]
    refs = json.loads((root/'evidence/revisions-latest.json').read_bytes())['references']
    files = {}
    for name in ['seed', *CORPUS] + (['current'] if edition == 'current' else []):
        ref = refs['selfhost' if name == 'seed' else name]
        paths = [('current.bf2.json','source.json','source_sha256')] if name=='current' else [
            (name+'.wire.json', name+'.json', 'source_sha256'),
            (name+'.bf', name+'.bf', 'reference_sha256')]
        for filename, dest, field in paths:
            data = (root/'fixtures'/filename).read_bytes()
            wire.require(wire.sha(data).hex()==ref[field], 'changed bundled fixture '+filename)
            files[dest] = data
    return (CURRENT if edition == 'current' else BASELINE), files


def bootstrap(args):
    """Only seal an archive after exact, per-stage comparisons and full trace replay."""
    out = args.out
    checking = args.verify
    if checking:
        manifest = json.loads((out / 'bootstrap.json').read_text())
        rev = manifest['revision']
        if args.fixtures:
            expected, inputs = bundled(args.fixtures)
            wire.require(rev == expected, 'wrong fixture edition')
        elif args.revision:
            wire.require(rev == revision(args.repo, args.revision), 'different pinned revision')
            inputs = pinned(args.repo, rev)
        else:
            inputs = {k: (out / k).read_bytes() for k in ['seed.bf','seed.json'] +
                      (['source.json'] if (out / 'source.json').exists() else []) +
                      [x+s for x in CORPUS for s in ['.json','.bf']]}
    else:
        if args.fixtures:
            rev, inputs = bundled(args.fixtures)
        else:
            rev = revision(args.repo, args.revision or BASELINE)
            inputs = pinned(args.repo, rev)
        if not args.resume:
            if shutil.disk_usage(out.parent).free < 9 * (1024**3):
                raise ValueError('provide an output volume with at least 9 GiB free for full traces')
            out.mkdir()
        elif (out / 'bootstrap.json').exists():
            raise ValueError('already complete, use --verify')

    def keep(name, data):
        p = out / name
        if checking or p.exists():
            wire.require(p.read_bytes() == data, f'changed file {name}')
        else:
            with p.open('xb') as f:
                f.write(data)

    keep('revision.txt', (rev+'\n').encode())
    for name, data in inputs.items():
        keep(name, data)
    seed = inputs['seed.bf']
    keep('seed-ledger.txt', wire.report(inputs['seed.json'], seed).encode())
    modern = 'source.json' in inputs
    source = inputs['source.json' if modern else 'seed.json']
    reference = wire.encode(source)
    keep('reference.bf', reference)
    stages = []

    def build(name, compiler, source_file, expected):
        path = out / name
        binary = out / compiler
        raw = out / source_file
        engine = os.environ['BAIFAIPROVER']
        print(f'{name}   {compiler} + {source_file}', flush=True)
        if not checking:
            if not path.exists():
                subprocess.run([engine, 'record', binary, raw, '--compress', '--out', path,
                                '--max-depth', '1000' if modern else '4096'], check=True)
            elif args.resume and not (path / 'result.json').exists():
                subprocess.run([engine, 'resume', path], check=True)
            elif not args.resume:
                raise ValueError('stage already exists')
        run = json.loads((path / 'run.json').read_text())
        wire.require(run['entry'] == 'selfhost.compile_wire_to_bf' and run['max_steps'] == 500000000
                     and run['max_depth'] == (1000 if modern else 4096), 'wrong compiler configuration')
        wire.require(binary.read_bytes() == (path/'compiler.bf').read_bytes(), 'wrong stage compiler')
        wire.require(raw.read_bytes() == (path/'input').read_bytes(), 'wrong stage source')
        result = json.loads((path / 'result.json').read_text())
        wire.require(result['status'] == 'returned', 'unsuccessful build')
        artifact = (path / 'output.bf').read_bytes()
        wire.require(artifact == expected, 'different output in '+name)
        keep(name+'-ledger.txt', wire.report(raw.read_bytes(), artifact).encode())
        subprocess.run([engine, 'check', path], check=True, stdout=subprocess.DEVNULL)
        stages.append(dict(name=name, compiler=compiler, source=source_file, **result))
        return name+'/output.bf'

    if modern:
        keep('expanded.json', expand(source))
        first = build('stage1', 'seed.bf', 'expanded.json', reference)
        original = 'source.json'
    else:
        wire.require(seed == reference, 'wrong historical seed')
        first, original = 'seed.bf', 'seed.json'
    second = build('stage2', first, original, reference)
    build('stage3', second, original, reference)
    for name in CORPUS:
        build('example-'+name, second, name+'.json', inputs[name+'.bf'])
    report = {'revision': rev, 'recorded': stages, 'compiler_bytes': len(reference),
              'compiler_sha256': wire.sha(reference).hex(), 'fixed_point': True,
              'claim': 'Reconstructed guest executions with byte correspondence. No historical attestation or universal correctness claim.'}
    keep('bootstrap.json', json.dumps(report, indent=2, sort_keys=True).encode())
    print(f'Checked {len(stages)} recorded executions for {rev}, {sum(s["rows"] for s in stages):,} rows')
