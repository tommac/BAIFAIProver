"""Explain a bounded window of a replayed recording in execution order."""
import json
import re
import subprocess

from correspondence import require, sha
from passes import read_volume

SYMBOLS = {'lt':'<','gt':'>','le':'≤','ge':'≥','eq':'=','ne':'≠','mul':'×','add':'+',
           'sub':'−','div':'÷','mod':'remainder after division by','and_bits':'AND','or_bits':'OR',
           'xor':'XOR','and':'and','or':'or','wadd':'+','wsub':'−','wmul':'×',
           'ushr':'shifted right with zero fill by','shr':'shifted right by','shl':'shifted left by'}
REGIONS = {'pre':'Check that the inputs are allowed.', 'body':'Start the main calculation.',
           'post':'Check the value being returned.', 'dec':'Calculate the measure for recursive calls.'}


def human(value):
    m=re.fullmatch(r'(X|S|L|M|T|tag)(\d+)@(\d+)',value)
    if not m:
        return value
    k,n,r=m.groups()
    origin='input' if r=='0' else 'row '+r
    if k=='tag':
        return f'choice {n} from {origin}'
    if k=='X' and n=='0':
        return 'empty bytes'
    unit={'X':'byte','S':'byte of text','L':'list item','M':'map entry','T':'tuple field'}[k]
    if n!='1':
        unit={'M':'map entries','S':'bytes of text'}.get(k,unit+'s')
    return f'{n} {unit} from {origin}'


def event(line,addresses):
    number,action,*a=line.split()
    row=dict(number=int(number),source=line)
    label=None
    step={}
    if action in ('ENTER','LEAVE','BIND','F','C','RANK','INV'):
        pc=int(a[0])
        label,step=addresses.get(pc,('unknown function',{}))
        row.update(pc=pc,function=label,path=step.get('path',''))
    if action=='ENTER':
        args=', '.join(human(x) for x in a[2:])
        text=f'Enter {label} at depth {a[1][1:]}'+(f' with {args}.' if args else ' with no arguments.')
    elif action=='LEAVE':
        text=f'{label} finishes with {human(a[2])}.'
    elif action=='REGION':
        text=REGIONS[a[0]]
    elif action in ('PRE','POST','INV'):
        what={'PRE':'Input check','POST':'Result check','INV':'Loop condition'}[action]
        text=what+(' passed.' if a[-1]=='true' else ' failed.')
    elif action in ('DEC','RANK'):
        rank=a[0] if action=='DEC' else a[1]
        old=re.search(r'previous=Some\((-?\d+)\)',line)
        text=f'The measure is {rank}.'
        if old and (action=='DEC' or 'back=true' in a):
            text+=f' It must be nonnegative and smaller than {old[1]}.'
        else:
            text+=' Save it for the next comparison.'
    elif action=='BIND':
        dest,v=a[1].split('=')
        text=f'Resume {label}. Store {human(v)} in {dest}.'
    elif action=='HALT':
        status={'returned':'Finished','failed':'Stopped with a failure','rejected':'The compiler rejected the input'}[a[0]]
        v=human(' '.join(a[1:-2]))
        text=f'{status} with {v}. Count {a[-2][2:]} calculation steps and {a[-1][2:]} contract steps.'
    elif action in ('F','C'):
        op=a[1]
        if op=='LIMIT':
            text=f'The step count {a[2]} exceeds the limit of {a[4]}.'
        elif op=='ret':
            text='Return '+human(a[2])+' from this region.'
        elif op=='trap':
            text='Stop at the explicit trap. '+step.get('english','')
        elif op=='call':
            args=', '.join(human(x) for x in a[2:])
            text=f'Pause here and call {step["target"]}'+(f' with {args}.' if args else '.')
        elif '!' in a:
            text=f'The operation {op} failed with {a[-1]}.'
        elif op in ('br','jmp','match'):
            reason={'br':f'The condition is {a[2]}. ', 'jmp':'', 'match':f'Use {human(a[2])}. '}[op]
            slots=', '.join(human(x) for x in a[5:])
            text=reason+f'Go to {a[4]}'+(f' with {slots}.' if slots else '.')
        else:
            dest,value=a[-1].split('=')
            args=[human(x) for x in a[2:-2]]
            if op in SYMBOLS and len(args)==2:
                if op in ('shl','shr','ushr'):
                    effective=int(args[1])%64
                    if str(effective)!=args[1]:
                        args[1]=f'{effective} ({args[1]} modulo 64)'
                expr=f'{args[0]} {SYMBOLS[op]} {args[1]}'
                if op in ('wadd','wsub','wmul'):
                    expr+=' with 64-bit wraparound'
                text=f'{expr} gives {human(value)}. Save it in {dest}.'
            elif op=='copy':
                text=f'Copy {args[0]} into {dest}.'
            else:
                text=step['english']+f' Here {dest} holds {human(value)}.'
    else:
        raise ValueError(f'unrecognized recording event {action}')
    if step.get('register_note') and step['register_note'] not in text:
        text+=' '+step['register_note']
    row['english']=text
    return row


def attach(module,rec,engine,first,last):
    require(module.get('image_sha256')==sha((rec/'compiler.bf').read_bytes()).hex(),
            'the supplied source does not describe this recording’s compiler')
    cfg=json.loads((rec/'run.json').read_bytes())
    receipt=json.loads((rec/'result.json').read_bytes())
    require(first<=receipt['rows'],'interval starts after the last row')
    subprocess.run([engine,'check',rec],check=True,stdout=subprocess.DEVNULL)
    last=min(last,receipt['rows'])
    addresses={}
    entry=None
    for f in module['functions']:
        if cfg['entry'] in [f['name'],*f['aliases']]:
            entry=f
        addresses[f['start']]=(f['name'],f)
        for step in f['steps']:
            addresses[step['start']]=(f['name'],step)
    require(entry is not None,'missing recorded entry')
    interval=[]
    for i in range((first-1)//500000,(last-1)//500000+1):
        path=rec/'trace'/(f'{i+1:06}.txt'+('.zst' if cfg['compress'] else ''))
        raw=read_volume(path)
        lines=raw.split(b'\n',last-i*500000)
        for line in lines[max(0,first-i*500000-1):last-i*500000]:
            # A non-final volume ends in LF.
            if line:
                interval.append(event(line.decode('utf8'),addresses))
    require([r['number'] for r in interval]==list(range(first,last+1)), 'unexpected row interval')
    output=''
    if (rec/'output.bin').exists() and receipt['output_bytes']<=32:
        output=' · output '+(rec/'output.bin').read_bytes().hex(' ').upper()
    entry['run']=dict(rows=interval,total=receipt['rows'],status=receipt['status'],
                      caption=f'{entry["name"]} · rows {first}–{last} of {receipt["rows"]}'+output)
    return entry['name']
