"""Run fixture and mutation tests, even in a checkout without generated records."""
from pathlib import Path
import os
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def main():
    repo = Path(sys.argv[1]).resolve() if len(sys.argv)>1 and sys.argv[1] else None
    engine = ROOT/'target/release/baifaiprover'
    with tempfile.TemporaryDirectory() as temp:
        pilot = Path(temp)/'pilot'
        subprocess.run([engine,'record','fixtures/seed.bf','--entry','bin.uleb128',
                        '--arg','300','--out',pilot],cwd=ROOT,check=True)
        env = dict(os.environ, BAIFAIPROVER=str(engine), BAIFAIPROVER_PILOT=str(pilot))
        if repo:
            env['BAIFAI_REPO'] = str(repo)
        else:
            env.pop('BAIFAI_REPO',None)
        for args in (['tools/test_correspondence.py'],['-m','unittest','discover','-s','tests']):
            subprocess.run([sys.executable,'-B',*args],env=env,cwd=ROOT,check=True)


if __name__ == '__main__':
    main()
