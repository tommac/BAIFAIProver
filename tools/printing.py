"""Lossless paginated editions. References always refer to row numbers, not PDF pages."""
from pathlib import Path
from itertools import islice
import json
import os
import re
import subprocess
import textwrap
import shutil
import correspondence as wire

ROOT = Path(__file__).resolve().parents[1]
WIDTH = 108
HEIGHT = 53


def dump(data):
    if not data:
        yield '00000000  '
    for i in range(0, len(data), 24):
        part=data[i:i+24]
        chars=''.join(chr(b) if 32<=b<=126 else '.' for b in part)
        yield f'{i:08d}  {part.hex(" "):71}  {chars}'


def display(text):
    # PDF remains portable with the standard Courier font. Preserve the full
    # spelling of other characters rather than quietly replacing missing glyphs.
    substitutions = str.maketrans({'≤':'<=','≥':'>=','≠':'!=','→':'->',
                                   '×':'x','−':'-','·':'*','’':"'",'“':'"','”':'"',
                                   '—':'--','–':'-','⌊':'floor(','⌋':')'})
    def exponent(match):
        value = match[0].translate(str.maketrans('⁰¹²³⁴⁵⁶⁷⁸⁹ᵏ⁻','0123456789k-'))
        return '^(' + value + ')' if '-' in value else '^' + value
    for line in text.splitlines():
        s=re.sub('[⁰¹²³⁴⁵⁶⁷⁸⁹ᵏ⁻]+',exponent,line)
        s=s.translate(substitutions).encode('ascii','backslashreplace').decode()
        yield from textwrap.wrap(s,WIDTH,subsequent_indent='  ',break_on_hyphens=False) or ['']


def trace_lines(path):
    def lines(f):
        for s in f:
            s=s.rstrip(b'\n')
            if s.isascii() and b'\\' not in s and len(s)<=WIDTH:
                yield s.decode('ascii')
            else:
                v=''.join(chr(b) if 32<=b<=126 and b!=92 else f'\\x{b:02x}' for b in s)
                yield v[:WIDTH]
                for offset in range(WIDTH,len(v),WIDTH-4):
                    yield '  + '+v[offset:offset+WIDTH-4]
    if path.suffix=='.zst':
        with subprocess.Popen(['zstd','-qdc','--',path],stdout=subprocess.PIPE) as p:
            yield from lines(p.stdout)
            if p.wait():
                raise ValueError('failed to unpack '+path.name)
    else:
        with path.open('rb') as f:
            yield from lines(f)


class Edition:
    def __init__(self,args):
        self.out=args.out
        self.pdf=args.format=='pdf'
        if self.pdf:
            from reportlab.pdfgen.canvas import Canvas
            self.canvas=Canvas
        self.out.mkdir(parents=True, exist_ok=False)
        self.index=[]

    def put(self,key,title,lines):
        source=iter(lines)
        page=0
        dest=None
        while True:
            chunk=list(islice(source,HEIGHT))
            if not chunk:
                break
            if page%400==0 and self.pdf:
                if dest:
                    dest.save()
                path=self.out/f'{key}-{page//400+1:03}.pdf'
                dest=self.canvas(str(path), pagesize=(612,792), pageCompression=1,invariant=True)
                dest.setTitle('BAIFAIProver / '+title)
                dest.setAuthor('BAIFAIProver')
            elif not self.pdf and dest is None:
                dest=(self.out/f'{key}.txt').open('x',encoding='ascii',newline='\n')
            page+=1
            if self.pdf:
                c=dest
                c.setFillColorRGB(.05,.36,.34)
                c.rect(0,785,612,7,fill=1,stroke=0)
                c.setFont('Helvetica-Bold',12)
                c.drawString(36,748,title)
                c.setFont('Courier',9)
                c.drawRightString(576,748,f'{key}   /   {page}')
                c.setFillColorRGB(.10,.18,.26)
                obj=c.beginText(36,716)
                obj.setFont('Courier',8.3,12.3)
                for line in chunk:
                    obj.textLine(line)
                c.drawText(obj)
                c.setFont('Helvetica',9)
                c.drawString(36,32,'BAIFAIProver    /    Paper audit    /    Format 1')
                c.showPage()
            else:
                dest.write(('' if page==1 else '\f')+
                           f'BAIFAIProver   |   {key}   |   {title}   |   page {page}\n\n' +
                           '\n'.join(chunk)+'\n')
        if dest is not None:
            dest.save() if self.pdf else dest.close()
        self.index.append(f'{key:15} {page:8d} pages   {title}')

    def close(self,notes):
        index='\n'.join(['BAIFAIProver    /    Contents', '',*notes,'',*self.index,''])
        (self.out/'CONTENTS.txt').write_text(index,encoding='utf8')
        print(self.out/'CONTENTS.txt')


def compiler_source(args,compiler):
    if args.compiler_source:
        return args.compiler_source.read_bytes()
    for name in ['seed.wire.json','current.bf2.json']:
        src=(ROOT/'fixtures'/name).read_bytes()
        if wire.encode(src)==compiler:
            return src
    raise ValueError('provide --compiler-source for this compiler')


def notes(receipt, one, history):
    lines = ['Offsets are decimal. Concatenate the middle hex columns to recover each file.',
             'In an empty file the sole offset 00000000 has no hex bytes.',
             'Text wraps at 108 columns. A leading + after two spaces continues the previous trace row.',
             r'After joining trace rows, \xHH denotes one byte, including \x5c for a literal backslash.',
             'Trace files carry 500000 original rows each, except the last. Carry all state across files.',
             'Non-ASCII prose uses ASCII notation. The byte tables are authoritative.',
             'Checking a printed excerpt establishes only the named interval given the starting state.',
             f'Execution status {receipt["status"]}. Rows {receipt["rows"]}.']
    if one is not None:
        return lines+['EXCERPT ONLY. All other volumes are omitted.']
    lines += ['The 06 examples have their own seed and showcase. Use their offsets only with those files.',
              'Theorem coverage is limited to the stated models. Human review is separate.']
    return lines+(['History covers committed paths. Long lines and binary changes are summarized.']
                  if history else ['Development history omitted. Supply --history to include the ledger.'])


def front(rec, source):
    compiler=(rec/'compiler.bf').read_bytes()
    compiler_map=wire.report(source,compiler)
    yield '01-rules','Rules of inference',display((ROOT/'docs/RULES.md').read_text())
    yield '02-config','Invocation / exact run.json',dump((rec/'run.json').read_bytes())
    yield '02-source','Compiler source',dump(source)
    yield '02-program','Compiler binary',dump(compiler)
    yield '02-input','Exact input',dump((rec/'input').read_bytes())
    yield '03-mapping','Source to compiler byte correspondence',display(compiler_map)
    yield '03-code','Decoded instructions',display((rec/'listing.txt').read_text())


def back(rec, archive, pass_index=None):
    if pass_index is None:
        import passes
        pass_index=passes.index(rec)
    if pass_index:
        yield '05-passes','Compiler pass index',display(pass_index)
    yield '05-result','Execution receipt / exact result.json',dump((rec/'result.json').read_bytes())
    for name in ('output.bin','output.bf'):
        if (rec/name).exists():
            raw=(rec/name).read_bytes()
            yield '05-bytes','Output bytes',dump(raw)
            if name=='output.bf':
                ledger=wire.report((rec/'input').read_bytes(),raw)
                yield '05-mapping','Source to output byte correspondence',display(ledger)
    for name in ('README','SafeDiv','Pilot','Pipeline'):
        p=ROOT/'formal'/f'{name}.md'
        yield '06-'+name,'Mathematical arguments / '+name,display(p.read_text())
    fixtures=ROOT/'fixtures'
    yield '06-seed','Example only / archived seed.bf',dump((fixtures/'seed.bf').read_bytes())
    yield '06-current','Example only / maintained compiler',dump(wire.encode((fixtures/'current.bf2.json').read_bytes()))
    yield '06-rows','Example only / archived bin.uleb128(300)',trace_lines(ROOT/'formal/BAIFAIProver/pilot-300.txt')
    yield '06-wire','Example only / safe_div.wire.json',dump((fixtures/'safe_div.wire.json').read_bytes())
    yield '06-showcase','Example only / total_showcase.bf',dump((fixtures/'showcase.bf').read_bytes())
    if archive:
        import history
        root=archive.resolve()
        history.offline(root,'HEAD',None)
        yield '07-history','Development ledger',display((root/'HISTORY.md').read_text())
        def changes():
            for p in sorted((root/'changes').glob('*.diff')):
                yield p.name
                yield from display(p.read_text())
        yield '07-changes','Change summaries and review prompts',changes()


def export(args):
    rec=args.record
    if args.primer:
        from primer import build
        return build(rec,args.out)
    receipt=json.loads((rec/'result.json').read_bytes())
    total=receipt['volumes']
    one=args.trace_volume
    if one is not None and not 1<=one<=total:
        raise ValueError('trace volume outside range')
    if one is None and args.format=='text':
        args.out.parent.mkdir(parents=True,exist_ok=True)
        needed=receipt['rows']*95+100_000_000
        if shutil.disk_usage(args.out.parent).free<needed:
            raise ValueError('insufficient estimated space, use --trace-volume or a larger destination')
    subprocess.run([os.environ['BAIFAIPROVER'],'check',rec],check=True,stdout=subprocess.DEVNULL)
    cfg=json.loads((rec/'run.json').read_bytes())
    ed=Edition(args)
    if one is None:
        source=compiler_source(args,(rec/'compiler.bf').read_bytes())
        for part in front(rec,source):
            ed.put(*part)
    for num in range(one or 1,(one or total)+1):
        name=f'{num:06}.txt'+('.zst' if cfg['compress'] else '')
        end=min(num*500000,receipt['rows'])
        ed.put(f'04-{num:06}',f'Execution rows {(num-1)*500000+1} to {end}',trace_lines(rec/'trace'/name))
    if one is None:
        for part in back(rec,args.history):
            ed.put(*part)
    ed.close(notes(receipt,one,args.history))
