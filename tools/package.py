"""Build an offline review kit from tracked files and fresh, small recordings."""
from pathlib import Path
import argparse
import subprocess
import tempfile
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED

ROOT = Path(__file__).resolve().parents[1]
ENGINE = ROOT/'target/release/baifaiprover'


def prepare(dest):
    def invoke(*args):
        subprocess.run([ENGINE, *args], cwd=ROOT, stdout=subprocess.DEVNULL, check=True)
    invoke('record','fixtures/seed.bf','--entry','bin.uleb128','--arg','300','--out',dest/'pilot')
    invoke('record','fixtures/seed.bf','fixtures/core.wire.json','--compress','--out',dest/'core')
    for name in ('pilot','core'):
        invoke('audit',dest/name)
    invoke('print',dest/'core','--out',dest/'paper-core')
    invoke('check_paper',dest/'core',dest/'paper-core','--compiler-source','fixtures/seed.wire.json')
    invoke('correspondence','fixtures/current.bf2.json','--emit',dest/'current.bf','--out',dest/'ledger')
    invoke('prove','--export',dest/'proofs.ndjson')


def collect(work):
    paths = {}
    for rel in ('README.md','LICENSE','NOTICE.md','CITATION.cff',
                '.gitignore','.gitattributes','Makefile',
                'formal/lean-toolchain','formal/lake-manifest.json','formal/lakefile.toml','formal/claims.txt'):
        paths[rel] = ROOT/rel
    for pattern in ('website/*.py','website/*.js','website/*.css','website/*.cjs','website/*.html',
                    'website/*.md','docs/*.md','docs/reader.png','prover/*.bfc','prover/*.bf','prover/*.c','prover/*.json','prover/c11/*.c','prover/c11/*.h','tools/*.py','tools/*.md','tools/guide.json','tests/*.py',
                    'reader/*.html','evidence/*.json','evidence/*.pdf','evidence/*.txt','fixtures/*.bfc',
                    'formal/*.md','formal/*.lean','formal/BAIFAIProver/*.lean',
                    'formal/BAIFAIProver/pilot-300.txt','fixtures/*.bf','fixtures/*.json'):
        for file in ROOT.glob(pattern):
            paths[file.relative_to(ROOT).as_posix()] = file
    for name in ('pilot','core','paper-core','current.bf','proofs.ndjson'):
        root=work/name
        for file in ([root] if root.is_file() else root.rglob('*')):
            if file.is_file():
                paths['output/'+file.relative_to(work).as_posix()]=file
    return paths


def write(dest):
    if dest.exists():
        raise ValueError(f'file exists: {dest}')
    dest.parent.mkdir(parents=True,exist_ok=True)
    with tempfile.TemporaryDirectory() as temp:
        work=Path(temp).resolve()
        prepare(work)
        paths=collect(work)
        with ZipFile(dest,'x') as z:
            for rel,path in sorted(paths.items()):
                if path.is_symlink() or path.resolve()!=path:
                    raise ValueError(f'unexpected link {rel}')
                member=ZipInfo('BAIFAIProver/'+rel)
                member.external_attr=0o100644 << 16
                z.writestr(member,path.read_bytes(),compress_type=ZIP_DEFLATED,compresslevel=6)
        with ZipFile(dest) as z:
            if z.testzip() is not None or len(z.namelist())!=len(paths):
                raise ValueError('archive integrity check failed')
        print(f'Checked {len(paths)} files in {dest} ({dest.stat().st_size:,} bytes)')


if __name__ == '__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--out',type=Path,default=ROOT/'output/BAIFAIProver.zip')
    try:
        write(p.parse_args().out)
    except (OSError,ValueError,subprocess.CalledProcessError) as e:
        p.exit(1,f'package: {e}\n')
