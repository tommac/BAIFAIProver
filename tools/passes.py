"""Navigation for the four outer calls of the pinned self-hosted compilers."""
import argparse
import json
from pathlib import Path
import re
import subprocess

COMPILERS = {'be62f1b7813237eea17bd6c919c455e08908b1d27550ae9c3607e8a5056f240b',
             '4542965b0d9f24e64b836ee3ffa89f052a994f8381b8c882ae52fd8ca6906fe0',
             'e1ecab6985814e6b205fd3bec2028c1e03b266cdecf5625962798b85ef128beb'}
NAMES = ('wire.parse_document', 'hash.integrate_wire_doc', 'check.check_module', 'bf.encode_module')


def read_volume(path):
    if path.suffix == '.zst':
        return subprocess.check_output(['zstd','-qdc','--',path])
    return path.read_bytes()


class Passes:
    def __init__(self, rec):
        self.run=json.loads((rec/'run.json').read_bytes())
        self.receipt=json.loads((rec/'result.json').read_bytes())
        self.supported=(self.run['compiler'] in COMPILERS and
                        self.run['entry']=='selfhost.compile_wire_to_bf' and
                        self.receipt['status']=='returned')
        if not self.supported:
            return
        aliases=dict(re.findall(r'^\d+ alias "([^"]+)" = (\d+)$',(rec/'listing.txt').read_text(),re.M))
        self.names={int(aliases[name]):name for name in NAMES}
        self.events=[]

    def feed(self, data):
        if not self.supported:
            return
        pos=0
        while True:
            pos=data.find(b' D1 ',pos)
            if pos<0:
                break
            start=data.rfind(b'\n',0,pos)+1
            end=data.index(b'\n',pos)
            num,event,pc,depth,args=data[start:end].decode().split(' ',4)
            if depth!='D1' or event not in ('ENTER','LEAVE') or int(pc) not in self.names:
                raise ValueError('unexpected top-level compiler call')
            self.events.append((int(num),event,int(pc),args))
            pos=end

    def text(self):
        if not self.supported:
            return ''
        if len(self.events)!=8:
            raise ValueError('expected four outer calls in a successful pinned build')
        rows=['BAIFAIProver / Pass index / inclusive rows',
              'Compiler  '+self.run['compiler'],'Input     '+self.run['input'],
              'Output    '+self.receipt['output_sha256'],'',
              'Check each address against the alias table. Each interval runs from ENTER D1 to LEAVE D1.',
              'The gaps contain the entry function, including call sites, bindings and the final halt.',
              'This index locates evidence. Replay the underlying rows to establish the calculation.','']
        prior=0
        for i,name in enumerate(NAMES):
            start,enter,pc,arg=self.events[2*i]
            end,leave,target,result=self.events[2*i+1]
            if not (prior<start<end<self.receipt['rows'] and enter=='ENTER' and leave=='LEAVE'
                    and pc==target and self.names[pc]==name):
                raise ValueError('wrong outer pass order or endpoints')
            rows += [f'{i+1}. {name} at byte {pc}',
                     f'   Rows {start} to {end} ({end-start+1} rows), volumes {(start-1)//500000+1} to {(end-1)//500000+1}',
                     f'   {arg} -> {result}']
            prior=end
        return '\n'.join(rows)+'\n'


def index(rec):
    scan=Passes(rec)
    if scan.supported:
        for path in sorted((rec/'trace').iterdir()):
            scan.feed(read_volume(path))
    return scan.text()


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('records',nargs='+',type=Path,help='record or bootstrap directories')
    args=p.parse_args()
    first=True
    for path in args.records:
        manifest=path/'bootstrap.json'
        paths=[path/s['name'] for s in json.loads(manifest.read_bytes())['recorded']] if manifest.exists() else [path]
        for record in paths:
            result=index(record)
            if not result:
                p.error(f'unsupported record for outer pass index at {record}')
            if not first:
                print()
            print(record,result,sep='\n',end='',flush=True)
            first=False
