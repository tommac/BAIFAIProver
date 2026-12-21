"""Translate BAIFAI v2 wire JSON, compact source or a checked recording into a human guide."""
import argparse
import base64
from collections import defaultdict
import gzip
import html
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

import correspondence as wire
import wire_words

ROOT = Path(__file__).resolve().parents[1]
FIX = ROOT / 'fixtures'
TEMPLATE = ROOT / 'reader' / 'template.html'
REGIONS = {'pre':'Before the call', 'dec':'Measure for recursive calls',
           'body':'Main calculation', 'post':'Check the result'}
TYPES = {'unit':'no value', 'i64':'signed 64-bit integer', 'bool':'true or false',
         'str':'text', 'bytes':'bytes', 'tuple':'group', 'sum':'choice', 'map':'map', 'list':'list'}
# Key guidance to exact nodes. A rename or an edited implementation must never
# silently inherit an explanation just because it has a familiar function name.
EXAMPLES = {
    '7fe31f1e15cdf758a07c4a48cf115d5175169aa892edc7a63bb4a0e793809fad':
        ('math.factorial', ['number'], 'Multiply all the whole numbers from 1 through the input. '
         'For 0 or 1, return 1. For a larger number, call this function again with one less, then multiply. '
         'The first check accepts only 0 through 20 so the result fits in a signed 64-bit integer.',
         '5! = 5 × 4 × 3 × 2 × 1 = 120'),
    '847f37ea87e446379d3b21e349d0ee4b9743563662a45fc36d70d36891d06fc4':
        ('math.sum_to', ['limit'], 'Add the numbers from 1 up to the limit. The loop carries a counter and '
         'a running total. Both start at zero. The limit must be between 0 and 100, inclusive.',
         'For a limit of 4, the total is 1 + 2 + 3 + 4 = 10.'),
    '602f9d08e1166796a2c1068b2487688db10d00e3793be1e75955ce15ec54e82e':
        ('math.abs', ['number'], 'Return the distance from zero. Negate a negative input and keep any other input. '
         'The most negative signed integer is excluded because its positive counterpart would overflow.',
         '−9 becomes 9. Both 0 and 9 stay unchanged.'),
    '0f00b5be2ffb8702238936ef81a2ea4dc844a0ed2daccf8863315a918baedb2c':
        ('math.clamp', ['number','lower bound','upper bound'], 'Keep the number inside a closed interval. '
         'Use the nearest boundary if it falls outside. The lower bound cannot exceed the upper bound.',
         'With bounds 0 and 7, the number 12 becomes 7.'),
    '89720b38a52763dda7b54909296ea58f631f78108a127bfbcdd7dca6c0adbe2a':
        ('test.arithmetic', [], 'Check two factorials, an absolute value and an upper-bound clamp against known answers.', ''),
    '9d2a142eb9c9eb20db43079e6e94d5681d8d515e94895bd0f5f323b4405752fe':
        ('test.loop_sum', [], 'Check that adding the numbers from 1 to 100 gives 5,050.', ''),
    'e770eefffab7cd5636b9c7bfcd7a3d1a1dcef56828da3ab40a4ce1aacef02572':
        ('safe_div', ['dividend','divisor','fallback'], 'Divide two integers, discarding the fractional part. '
         'If the divisor is zero or the answer would overflow, return the fallback without trying the unsafe operation.',
         'For 9 divided by 0 with fallback 42, the result is 42.'),
    '82ee97e6aea86358509d90c1b2cf925f82d8c78eeed009a01821cd5208636c4a':
        ('bin.uleb128', ['number'], 'Pack the low 32 bits of the input into as few bytes as possible. '
         'Take seven bits at a time, starting at the right. Set the high bit on every byte except the last '
         'to tell a reader that another byte follows.',
         '300 = 2 × 128 + 44. Mark 44 as continuing by adding 128. The two bytes are AC and 02.'),
    '490121cf9c89521841a94fc8f50c11fed517296459673909611d7dadd5ae4de3':
        ('bin.u8', ['number'], 'Keep just the lowest eight bits. Use them as an index into a table containing '
         'all 256 byte values, then return the one byte at that position.', 'Taking the low byte of 300 gives 44, or 2C in hexadecimal.')
}


def type_name(t, depth=0):
    label = TYPES[t[0]]
    if len(t)==1:
        return label
    if depth>=2 or len(t)>5:
        return label + (f' of {len(t)-1} fields' if t[0]=='tuple' else '')
    children = [type_name(c, depth+1) for c in t[1:]]
    if t[0]=='list':
        return 'list of '+children[0]+' values'
    if t[0]=='map':
        return 'map from '+children[0]+' to '+children[1]
    return label+' ('+(', ' if t[0]=='tuple' else ' or ').join(children)+')'


def coordinates(rows):
    """Preserve the encoder's physical order while indexing original declaration paths."""
    index = {}
    start = 0
    current = None
    for label,data in rows:
        if label.startswith('declarations['):
            current = label.split(' ',1)[0]
            index[current] = (start, start+len(data)+int.from_bytes(data[32:36],'little'))
        elif re.match(r'(body|pre|dec|post)\.b\[\d+\]', label):
            index[current+'.'+label.split(' ',1)[0]] = (start,start+len(data))
        start += len(data)
    return index


def load_notes():
    notes=json.loads((ROOT/'tools/guide.json').read_text(encoding='utf8'))
    for key,(name,inputs,summary,example) in EXAMPLES.items():
        notes[key]=dict(name=name,inputs=inputs,summary=summary,example=example)
    return notes


def describe_wire(data, binary=None):
    model,rows = wire.reconstruct(data)
    image=b''.join(b for _,b in rows)
    if binary is not None:
        wire.verify(data,binary)
    index=coordinates(rows)
    names={v.hex():n for n,v in model.ids.items()}
    aliases=defaultdict(list)
    for name,key in model.aliases.items():
        bind=names[key.hex()]
        if name!=bind:
            aliases[bind].append(name)
    notes=load_notes()
    functions=[]
    for name,decl in model.nodes.items():
        key=model.ids[name].hex()
        prefix=f'declarations[{model.indices[name]}]'
        note=notes.get(key,{})
        if note.get('name')!=name or len(note.get('inputs',[]))!=len(decl.get('in',[])):
            note={}
        def typename(t):
            return type_name(wire.type_tree(t,model.pool))

        def resolve(ref):
            if ref=='@self':
                return name
            return names[ref[1:].lower()] if ref.startswith('#') else ref[1:]

        def operand(v):
            if v=='$ret':
                return 'the returned value'
            if not isinstance(v,str):
                return 'unit' if v is None else wire.show(v)
            i=int(v[1:])
            if v[0]=='$':
                labels=note.get('inputs',[])
                return (labels[i]+' ('+v+')') if i<len(labels) else f'input {i} ({v})'
            return ('slot ' if v[0]=='^' else 'value ')+v

        calls=[]
        steps=[]
        for region,title in REGIONS.items():
            if region not in decl:
                continue
            # The VM numbers registers by definition order within each region.
            destinations=(ins[0] for b in decl[region]['b'] for ins in b['i'])
            dense={reg:i for i,reg in enumerate(destinations) if reg!=i}
            for j,b in enumerate(decl[region]['b']):
                base=f'{prefix}.{region}.b[{j}]'
                def add(path,source,text,op):
                    start,end=index[path]
                    steps.append(dict(region=region,block=j,section=f'{title} · B{j}',
                                      path=path,start=start,end=end,op=op,source=wire.show(source),english=text))
                slots=b.get('p',[])
                meta={k:v for k,v in b.items() if k not in ('i','t')}
                if slots or b.get('loop') or 'inv' in b or 'dec' in b:
                    msg=[]
                    if b.get('loop'):
                        msg.append('This block is the loop header.')
                    if slots:
                        msg.append('Receive '+', '.join(f'^{k} ({typename(t)})' for k,t in enumerate(slots))+'.')
                    if 'inv' in b:
                        msg.append('After the instructions, check that '+operand(b['inv'])+' is true.')
                    if 'dec' in b and b.get('loop'):
                        msg.append('On a return through the loop, check that '+operand(b['dec'])+
                                   ' is nonnegative and smaller than the previous measure.')
                    elif 'dec' in b:
                        msg.append('The measure is inactive because this block is not a loop header.')
                    add(base,meta,' '.join(msg),'block')
                for k,ins in enumerate(b['i']):
                    text=wire_words.instruction(ins,resolve,operand)
                    add(f'{base}.i[{k}]',ins,text,ins[1])
                    if ins[0] in dense:
                        note_text=f'Source %{ins[0]} is register %{dense[ins[0]]} in the recording.'
                        steps[-1]['register_note']=note_text
                        steps[-1]['english']+=' '+note_text
                    if ins[1] in ('call','call_self'):
                        target=resolve(ins[2]) if ins[1]=='call' else name
                        steps[-1]['target']=target
                        if target not in calls:
                            calls.append(target)
                term=b['t']
                add(base+'.t',term,wire_words.terminator(term,operand),term[0])
        inputs=[f'{operand("$"+str(k))} · {typename(t)}' for k,t in enumerate(decl.get('in',[]))]
        output=typename(decl['out'])
        counts={r:len(decl[r]['b']) for r in REGIONS if r in decl}
        fallback=f'Takes {len(inputs)} inputs and returns {output}.'
        if 'body' in counts:
            fallback+=f' Its main calculation has {counts["body"]} blocks.'
        if calls:
            fallback+=' Direct calls include '+', '.join(calls[:4])+'.'
        start,end=index[prefix]
        functions.append(dict(name=name,kind=decl['k'],aliases=aliases[name],key=key,
                              inputs=inputs,output=output,effects=decl.get('eff',[]),start=start,end=end,
                              source=json.dumps(decl,indent=2,ensure_ascii=False),path=prefix,
                              summary=note.get('summary',fallback),example=note.get('example',''),
                              basis='Guide for this exact node' if note else 'Structure only',
                              steps=steps,calls=calls,regions=counts))
    return dict(title=model.root['name'],profile='Flat-SSA v2',source_sha256=wire.sha(data).hex(),
                image_sha256=wire.sha(image).hex(),matched=binary is not None,functions=functions)


def load(path,binary=None):
    data=path.read_bytes()
    if path.suffix=='.bfc':
        import compact_words
        wire.require(binary is None,'compact syntax has no binary mapping in this reader')
        functions=compact_words.translate(data.decode('utf8'))
        for f in functions:
            f.update(basis='Compact syntax reading',aliases=[],example='',inputs=[],output='',effects=[])
            for s in f['steps']:
                s['section']='Source lines'
        result=dict(title=path.stem,profile='Compact source',source_sha256=wire.sha(data).hex(),functions=functions)
    else:
        if path.suffix=='.bf':
            wire.require(binary is None,'supply either a .bf alone or wire JSON with --binary')
            image=data
            for src in sorted(FIX.glob('*.json')):
                data=src.read_bytes()
                if wire.encode(data)==image:
                    break
            else:
                raise ValueError('unknown binary, give the matching wire JSON with --binary FILE.bf')
        else:
            image=binary.read_bytes() if binary else None
        result=describe_wire(data,image)
    wire.require(result['functions'],'no functions or tests to explain')
    callers=defaultdict(list)
    for f in result['functions']:
        for dest in f['calls']:
            callers[dest].append(f['name'])
    for f in result['functions']:
        f['callers']=callers[f['name']]
    return result


def find(module,name):
    for f in module['functions']:
        if name == f['name'] or name in f['aliases']:
            return f
    raise ValueError(f'unknown function {name!r} in {module["title"]}')


def format_markdown(module, functions):
    def cell(s):
        return html.escape(str(s)).replace('|','&#124;').replace(chr(10),'<br>').replace(chr(96),'&#96;')

    lines=['# '+cell(module['title']),'',module['profile']+' · English reading guide',
           '', 'This guide explains source code. Check the original instructions and rules for evidence.', '']
    if 'image_sha256' in module:
        basis='Compared with supplied bytes' if module['matched'] else 'Reconstructed from wire source'
        lines += [basis+' · SHA-256 '+module['image_sha256'],'']
    for f in functions:
        lines += ['## '+cell(f['name']),'',cell(f['summary']),'',f['basis']+'.','']
        if f['example']:
            lines += ['**Example**  '+cell(f['example']),'']
        for label,fields in [('Inputs',f['inputs']),('Returns',[f['output']] if f['output'] else []),
                              ('Effects',f['effects']),('Calls',f['calls']),('Called by',f['callers'])]:
            if fields:
                lines += ['**'+label+'**  '+cell(' · '.join(fields)),'']
        if 'key' in f:
            lines += [f'Node {f["key"]} · bytes [{f["start"]}, {f["end"]})','']
        section=None
        for s in f['steps']:
            if s['section']!=section:
                section=s['section']
                lines += ['','### '+section,'','| Location | BAIFAI | In plain English |','| --- | --- | --- |']
            loc=f'{s["path"]} · byte {s["start"]}' if 'path' in s else f'Line {s["line"]}'
            lines.append(f'| {cell(loc)} | <code>{cell(s["source"])}</code> | {cell(s["english"])} |')
        if f.get('run'):
            lines += ['','### Recorded example','',cell(f['run']['caption']),'',
                      '| Row | Recorded event | What happened |','| ---: | --- | --- |']
            for row in f['run']['rows']:
                lines.append(f'| {row["number"]} | <code>{cell(row["source"])}</code> | {cell(row["english"])} |')
        lines.append('')
    return '\n'.join(lines)


def render_html(modules, initial):
    # Literal '<' would let source data terminate the script element.
    data=json.dumps(dict(modules=modules,initial=initial),ensure_ascii=True,separators=(',',':'))
    if len(data)>2_000_000:
        data=json.dumps({'gzip':base64.b64encode(gzip.compress(data.encode('ascii'),mtime=0)).decode('ascii')})
    license_text = (ROOT / 'LICENSE').read_text(encoding='utf8')
    template = TEMPLATE.read_text(encoding='utf8').replace('@@LICENSE@@', html.escape(license_text))
    return template.replace('@@PAYLOAD@@', data.replace('<',r'\u003c'))


def engine():
    return os.environ.get('BAIFAIPROVER',str(ROOT/'target/release/baifaiprover'))


def book():
    """Build arithmetic, guarded division and compact examples plus two compiler versions."""
    from trace_words import attach
    modules=[]
    with tempfile.TemporaryDirectory() as tmp:
        for filename,title,examples in [
            ('core.wire.json','Everyday arithmetic',{'math.factorial':[5],'math.abs':[-9],'math.sum_to':[4],'math.clamp':[12,0,7]}),
            ('safe_div.wire.json','Guarded division',{'safe_div':[9,0,42]}),
            ('reading.bfc','Compact syntax',{}),
            ('current.bf2.json','Maintained compiler',{}),
            ('seed.wire.json','Archived compiler',{'bin.uleb128':[300],'bin.u8':[300]})]:
            src=FIX/filename
            module=load(src)
            module['title']=title
            modules.append(module)
            if not examples:
                continue
            image=Path(tmp)/f'{len(modules)}.bf'
            image.write_bytes(wire.encode(src.read_bytes()))
            for name,args in examples.items():
                rec=Path(tmp)/name
                cmd=[engine(),'record',image,'--entry',name,'--out',rec]
                for a in args:
                    cmd.extend(['--arg',str(a)])
                subprocess.run(cmd,check=True,stdout=subprocess.DEVNULL)
                called=attach(module,rec,engine(),1,5000)
                if name=='bin.uleb128':
                    wire.require((rec/'trace/000001.txt').read_bytes()==(ROOT/'formal/BAIFAIProver/pilot-300.txt').read_bytes(),
                                 'book pilot differs from the Lean fixture')
                wire.require(called==name,'example entry mismatch')
    return modules


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('source',type=Path,nargs='?',help='wire JSON, compact .bfc, or a known .bf')
    p.add_argument('--binary',type=Path,help='require exact binary correspondence for the wire source')
    p.add_argument('--function',help='function or alias to select')
    p.add_argument('--format',choices=('markdown','json','html'),help='defaults to Markdown or the output suffix')
    p.add_argument('--out',type=Path,help='new file, otherwise stdout')
    p.add_argument('--book',action='store_true',help='build the complete offline HTML reader with recorded examples')
    p.add_argument('--record',type=Path,help='replay a record for this wire module and explain its entry')
    p.add_argument('--rows',metavar='FIRST:LAST',help='inclusive recording interval, at most 5000 rows')
    a=p.parse_args()
    if a.book:
        if a.source or a.binary or a.record or a.rows or a.function or a.format not in (None,'html'):
            p.error('--book is a standalone HTML export')
        content=render_html(book(),'math.factorial')
    else:
        if not a.source or (a.rows and not a.record):
            p.error('provide a source and use --rows only with --record')
        module=load(a.source,a.binary)
        selected=a.function
        if a.record:
            from trace_words import attach
            first,last=1,200
            if a.rows:
                first,last=map(int,a.rows.split(':'))
                wire.require(1<=first<=last and last-first<5000,'expected 1 to 5000 rows')
            name=attach(module,a.record,engine(),first,last)
            wire.require(not selected or find(module,selected)['name']==name,'record is for another entry')
            selected=name
        functions=[find(module,selected)] if selected else module['functions']
        form=a.format or {'.html':'html','.json':'json'}.get(a.out.suffix if a.out else '', 'markdown')
        if form=='html':
            content=render_html([module],functions[0]['name'])
        elif form=='json':
            content=json.dumps(dict(module,functions=functions),ensure_ascii=False,indent=2)+'\n'
        else:
            content=format_markdown(module,functions)
    if a.out:
        a.out.parent.mkdir(parents=True,exist_ok=True)
        with a.out.open('x',encoding='utf8') as out:
            out.write(content)
        print(a.out)
    else:
        sys.stdout.write(content)


if __name__=='__main__':
    try:
        main()
    except (OSError,ValueError,TypeError,KeyError,IndexError,RecursionError,subprocess.CalledProcessError) as e:
        sys.exit(f'explain: {e}')
