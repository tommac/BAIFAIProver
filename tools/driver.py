#!/usr/bin/env python3
"""BAIFAIProver commands that combine the recorder, proof library and portable ledgers."""
import argparse
import json
from pathlib import Path
import re
import os
import shutil
import sys
import subprocess
import tempfile
import bootstrap
import correspondence
import manual
import passes

ROOT = Path(__file__).resolve().parents[1]
FORMAL = ROOT/'formal'


def bind_pilot(project):
    """Connect Lean's concrete transcriptions to freshly generated external evidence."""
    seed = (ROOT/'fixtures/seed.bf').read_bytes()
    def literal_bytes(module, name):
        src=(project/'BAIFAIProver'/f'{module}.lean').read_text()
        literal = src.split(f'def {name} : Bytes := [',1)[1].split(']',1)[0]
        return bytes(int(b.strip(),16) for b in literal.split(','))
    for module, name, start, size in [('Pilot','rawU8',60216,100),
                                     ('Pilot','rawUleb',118354,238),
                                     ('Guest','table',12952,256)]:
        if seed[start:start+size]!=literal_bytes(module,name):
            raise ValueError(f'different Lean literal at seed byte {start}')
    current=(ROOT/'fixtures/current.bf2.json').read_bytes()
    latest=(ROOT/'fixtures/latest.bf2.json').read_bytes()
    for tag,source,binary,start in [('Seed',(ROOT/'fixtures/seed.wire.json').read_bytes(),seed,57073),
                                    ('Current',current,correspondence.encode(current),87785),
                                    ('Latest',latest,correspondence.encode(latest),44244)]:
        model,_=correspondence.verify(source,binary)
        body=literal_bytes('Pipeline','raw'+tag)
        if correspondence.sha(binary).hex() not in passes.COMPILERS or binary[start:start+299]!=body:
            raise ValueError(f'{tag} compiler entry bytes differ')
        for name,pc in zip(('selfhost.compile_wire_to_bf',*passes.NAMES),(0,53,120,187,254)):
            if body[pc:pc+32]!=model.aliases[name]:
                raise ValueError(f'{tag} target mismatch for {name}')
        print(f'{tag} matches the 299-byte compiler entry and all four pass targets.')
    fixture=(project/'BAIFAIProver/pilot-300.txt').read_bytes()
    with tempfile.TemporaryDirectory() as work:
        rec=Path(work)/'fresh'
        subprocess.run([os.environ['BAIFAIPROVER'],'record',manual.DEFAULT_SEED,
                        '--entry','bin.uleb128','--arg','300','--out',rec],
                       check=True,stdout=subprocess.DEVNULL)
        print(manual.audit(rec,300,manual.DEFAULT_SEED))
        manual.compare_rows((rec/'trace/000001.txt').read_bytes(),fixture)
    # Both modules use T0 = i64 and this node has no pool or call dependencies.
    # Its 32-byte ID, length and 156-byte body must all be identical.
    standalone=correspondence.encode((ROOT/'fixtures/safe_div.wire.json').read_bytes())
    showcase=(ROOT/'fixtures/showcase.bf').read_bytes()
    if (correspondence.sha(showcase).hex()!='018f9c69047ad0380e4d88b59aafc5078f96ae480f8e4bce6b0434f11c8e3a55'
        or standalone[92:284]!=showcase[3927:4119]):
        raise ValueError('guarded division node differs from the pinned showcase')
    print('safe_div matches the 192-byte node in the pinned showcase.')


def replay(project, claims, dest):
    """Export the named statements and replay the same file in both kernels."""
    raw = project/'proofs.ndjson'
    with raw.open('xb') as out:
        subprocess.run(['lake','env','leanexport','BAIFAIProver','--',*sorted(claims)],
                       cwd=project, stdout=out, check=True)
    names={0:''}
    found={}
    with raw.open(encoding='utf-8') as lines:
        for line in lines:
            row=json.loads(line)
            if 'in' in row:
                part=row.get('str',row.get('num'))
                suffix=str(part.get('str',part.get('i')))
                names[row['in']]=(names[part['pre']]+'.'+suffix).strip('.')
            for kind in ('thm','def'):
                if kind in row:
                    found[names[row[kind]['name']]]=kind
    for name in claims:
        kind='def' if name=='BAIFAIProver.SSA.dense' else 'thm'
        if found.get(name)!=kind:
            raise ValueError(f'expected exported {kind} {name}')
    for tool, flag in [('leanchecker','--from-export'),('lean4lean','--import')]:
        result=subprocess.run(['lake','env',tool,flag,raw],cwd=project,check=True,
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT,text=True)
        print(tool, result.stdout.strip())
    dest.parent.mkdir(parents=True,exist_ok=True)
    with dest.open('xb') as out:
        out.write(raw.read_bytes())
    print(f'Exported {len(claims)} named declarations to {dest}')


def prove(project, export):
    """Check declarations in the pinned project, including all public dependency audits."""
    paths = [project/'BAIFAIProver.lean', *sorted((project/'BAIFAIProver').glob('*.lean'))]
    expected = 0
    for path in paths:
        src = path.read_text()
        if re.search(r'\b(sorry|admit|axiom|native_decide|unsafe|implemented_by)\b', src):
            raise ValueError(f'disallowed proof construct in {path.name}')
        expected += len(re.findall('^#print axioms ', src, re.M))
    claims=set((project/'claims.txt').read_text().split())
    if len(claims) != expected or expected < 51:
        raise ValueError('missing required dependency audits')
    subprocess.run(['lake','build'], cwd=project, check=True, stdout=subprocess.DEVNULL)
    results = []
    for path in paths:
        if '#print axioms ' in path.read_text():
            output = subprocess.check_output(['lake','env','lean',str(path.relative_to(project))],
                                             cwd=project, text=True)
            for name, ax in re.findall(r"^'([^']+)' (?:does not depend on any axioms|depends on axioms: \[([^\]]*)\])$",output,re.M):
                extra = set(ax.split(', ')) - {'','propext','Quot.sound','Classical.choice'}
                if extra:
                    raise ValueError(f'unexpected assumptions for {name}: {extra}')
                results.append((name,ax))
    if len(results) != expected or {x[0] for x in results} != claims:
        raise ValueError(f'expected {expected} distinct audits, got {len(results)}')
    bind_pilot(project)
    print((FORMAL/'lean-toolchain').read_text().strip())
    for name, deps in results:
        print(name, ' | ', deps or 'no axioms')
    print(f'{expected} audited declarations. See formal/README.md for the model boundaries.')
    if export:
        replay(project,claims,export)


def coverage(args):
    summary = {'scope':'Guest execution and source correspondence are separate from theorems.',
               'manual_review':'No claim of independent human review.',
               'formal_models':[], 'runs':{}, 'unproved':[
                   'General JSON parsing, linking, type-checking and serialization correctness',
                   'All VM transitions and correspondence with Rust on arbitrary programs',
                   'End-to-end semantic preservation and compiler termination on all valid inputs',
                   'Correctness of the host, hardware and original historical executions']}
    summary['formal_models']=(FORMAL/'claims.txt').read_text().split()
    summary['audit_instruction']='Run baifaiprover prove for a fresh Lean check. This list is an inventory.'
    for p in sorted(args.dir.rglob('result.json')):
        if not (p.parent/'run.json').exists():
            continue
        r=json.loads(p.read_bytes())
        summary['runs'][str(p.parent.relative_to(args.dir))]=dict(
            recorded=r['status'],rows=r['rows'],steps=r['steps'],contract_steps=r['contract_steps'],
            replay='unverified by inventory')
    for f in ('seed.wire.json','current.bf2.json'):
        model=correspondence.Reconstruction((ROOT/'fixtures'/f).read_bytes())
        names={v.hex():k for k,v in model.ids.items()}
        seen=set()
        todo=['selfhost.compile_wire_to_bf']
        while todo:
            name=todo.pop()
            if name in seen:
                continue
            seen.add(name)
            for inst in correspondence.instructions(model.nodes[name]):
                if inst[1]=='call' and inst[2]!='@self':
                    todo.append(names[inst[2][1:].lower()] if inst[2].startswith('#') else inst[2][1:])
        summary[f]={'declarations':len(model.nodes),'compile_closure':len(seen),
                    'instruction_spellings':sorted({i[1] for k in seen for i in correspondence.instructions(model.nodes[k])}),
                    'reachable':sorted(seen),'all_function_bodies_formally_verified':False}
    print(json.dumps(summary,indent=2))


def audit(args):
    """Join one trace to independently reconstructed binary images."""
    from printing import compiler_source
    rec=args.record
    subprocess.run([os.environ['BAIFAIPROVER'],'check',rec],check=True)
    program=(rec/'compiler.bf').read_bytes()
    correspondence.verify(compiler_source(args,program),program)
    if (rec/'output.bf').exists():
        correspondence.verify((rec/'input').read_bytes(),(rec/'output.bf').read_bytes())
        print('Independent compiler and output reconstructions both match every byte.')
    elif json.loads((rec/'run.json').read_bytes())['entry']=='bin.uleb128' and program==(ROOT/'fixtures/seed.bf').read_bytes():
        print(manual.audit(rec,json.loads((rec/'input').read_bytes())[0],manual.DEFAULT_SEED))
    else:
        print('Compiler bytes and recording agree. No translation claim for this invocation.')


def main():
    if len(sys.argv)>1 and sys.argv[1] in ('history','correspondence','manual','revisions','impact','check_paper','history_paper','passes','explain'):
        tool = Path(__file__).with_name(sys.argv[1]+'.py')
        return subprocess.call([sys.executable,'-B',tool,*sys.argv[2:]])
    p=argparse.ArgumentParser(description='BAIFAIProver   /   independent BAIFAI v2 build records',
                              formatter_class=argparse.RawDescriptionHelpFormatter,
                              epilog="""Recorder commands
  inspect FILE.bf
  record COMPILER.bf WIRE.json --out NEWDIR [--compress]
  record MODULE.bf --entry FUNCTION --arg N ... --out NEWDIR
  check DIR     replay and compare every row and byte
  resume DIR    replay existing sealed volumes and complete an interrupted record

Integer calls use signed decimal arguments. Default max-steps is 500000000 and
max-depth is 4096. Other commands accept --help.""")
    sub=p.add_subparsers(dest='action',required=True)
    for name,helptext in [('explain','read BAIFAI source or a recorded execution in plain English'),
                          ('history','archive or restore Git history'),('manual','audit a seed ULEB record'),
                          ('correspondence','independent source to binary ledger'),('revisions','optional historical host check'),
                          ('history_paper','print the exact Git objects'),('passes','locate the four outer compiler calls'),
                          ('impact','compare guest sources and affected callers'),('check_paper','compare printed text and raw trace')]:
        sub.add_parser(name, help=helptext)
    a=sub.add_parser('audit',help='replay and compare the source and binary independently')
    a.add_argument('record',type=Path)
    a.add_argument('--compiler-source',type=Path)
    proof=sub.add_parser('prove',help='build the pinned Lean modules and check axiom dependencies')
    proof.add_argument('--export',type=Path,help='also replay the proof export in leanchecker and lean4lean, save to a new file')
    b=sub.add_parser('bootstrap',help='reconstruct and replay both guest generations and all four fixtures')
    b.add_argument('--repo',type=Path,default=ROOT.parent/'baifai')
    inputs=b.add_mutually_exclusive_group()
    inputs.add_argument('--revision',help='Git revision, defaults to 92054d7 for a new build')
    inputs.add_argument('--fixtures',choices=['archived','current'],help='use the bundled, pinned inputs without Git')
    b.add_argument('--out',type=Path,default=Path('bootstrap-record'))
    mode=b.add_mutually_exclusive_group()
    mode.add_argument('--verify',action='store_true',help='check archive offline; supply --revision to compare Git inputs too')
    mode.add_argument('--resume',action='store_true')
    c=sub.add_parser('coverage',help='list proof targets, execution records and gaps')
    c.add_argument('--dir',type=Path,default=ROOT/'output')
    t=sub.add_parser('print',help='printable paginated text or PDF volumes')
    t.add_argument('record',type=Path)
    t.add_argument('--out',type=Path,default=Path('print-record'))
    t.add_argument('--format',choices=['text','pdf'],default='text')
    t.add_argument('--trace-volume',type=int,help='one physical trace volume only, starting at 1')
    t.add_argument('--compiler-source',type=Path,help='include source and check exact compiler correspondence')
    t.add_argument('--history', type=Path,help='include development ledger and changes')
    t.add_argument('--primer',action='store_true',help='short PDF for the 300 example with exact code excerpts and all rows')
    args=p.parse_args()
    if args.action=='prove':
        # Build without old .olean files, even when only include_str data changed.
        with tempfile.TemporaryDirectory() as work:
            project=Path(work)/'formal'
            shutil.copytree(FORMAL,project,ignore=shutil.ignore_patterns('.lake'))
            prove(project,args.export)
    elif args.action=='bootstrap':
        bootstrap.bootstrap(args)
    elif args.action=='coverage':
        coverage(args)
    elif args.action=='audit':
        audit(args)
    elif args.action=='print':
        import printing
        printing.export(args)
    return 0


if __name__=='__main__':
    try:
        sys.exit(main())
    except (ValueError,KeyError,OSError,subprocess.CalledProcessError,ImportError) as e:
        sys.exit(f'baifaiprover: {e}')
