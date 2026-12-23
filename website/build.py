"""Add /prover/ to a copy of a built BAIFAI site. No network or sibling writes."""
import argparse
import base64
import gzip
import hashlib
from html import escape
import json
from pathlib import Path
import re
import shutil

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
HOST = 'https://baifai.dev'
PAGES = [
    ['BAIFAI Prover', '/prover/', 'Check the compiler by hand.',
     'Paper verification printable compiler PDF proof Lean self-hosted build'],
    ['BAIFAI Reader', '/prover/reader/', 'Read BAIFAI functions in plain English.',
     'Line by line translator factorial compact wire instructions compiler passes'],
    ['A compiler calculation', '/prover/#trace', 'Follow all 51 rows of a byte calculation.',
     'bin.uleb128 300 AC 02 byte encoding steps'],
    ['Download and run BAIFAI and Prover', '/prover/#downloads',
     'Build the language or audit your first compiler recording.',
     'Install latest source ZIP GitHub BAIFAI C11 clang Make Python macOS Linux BAIFAIProver'],
]
RESOURCES = {
    'calculation.pdf':'evidence/Compiler-calculation.pdf',
    'trace.txt':'formal/BAIFAIProver/pilot-300.txt',
    'argument.txt':'formal/Pilot.md',
    'rules.txt':'docs/RULES.md',
    'worksheet.txt':'docs/REVIEW.md',
    'lean.txt':'evidence/lean-audit.txt',
    'passes.txt':'evidence/pass-index.txt',
}
BASE = ('index.html', 'docs/index.html', 'docs/verification/index.html',
        'search.json', 'llms.txt', 'sitemap.xml')


def replace(text, marker, value):
    if text.count(marker) != 1:
        raise ValueError(f'Expected one {marker[:80]!r} in site template')
    return text.replace(marker, value)


def write(dest, text):
    dest.parent.mkdir(exist_ok=True, parents=True)
    with dest.open('x', encoding='utf-8') as f:
        f.write(text)


def online_reader(dest):
    # The offline book uses inline assets. Extract them for the site's strict CSP.
    book = (ROOT/'reader/BAIFAI-Reader.html').read_text()
    payload = re.search(r'<script id="payload" type="application/json">(.*?)</script>', book)[1]
    data = json.loads(gzip.decompress(base64.b64decode(json.loads(payload)['gzip'])))
    modules = data['modules']
    if [len(m['functions']) for m in modules] != [6,1,5,182,179]:
        raise ValueError('Review the new Reader modules before publishing')
    for mod, source in zip(modules, ('core.wire.json','safe_div.wire.json','reading.bfc',
                                   'current.bf2.json','seed.wire.json')):
        if mod['source_sha256'] != hashlib.sha256((ROOT/'fixtures'/source).read_bytes()).hexdigest():
            raise ValueError(f'Stale book for {source}')
    runs = {f['name']:f['run'] for m in modules for f in m['functions'] if 'run' in f}
    rows = runs['bin.uleb128']['rows']
    if (len(runs)!=7 or len(rows)!=51 or
            [r['source'] for r in rows] != (dest/'trace.txt').read_text().splitlines()):
        raise ValueError('Reader differs from checked 300 trace')
    style = re.search(r'<style>(.*?)</style>',book,re.S)
    code = re.search(r'<script>(.*?)</script>',book,re.S)
    styles = style[1] + (HERE/'reader.css').read_text()
    script = replace(code[1],'moduleAt(0,initial);',(HERE/'select.js').read_text())
    book = replace(book,style[0],'<link rel="stylesheet" href="/prover/reader/style.css">')
    book = replace(book,code[0],'<script src="/prover/reader/app.js" defer></script>')
    policy = re.search(r'<meta http-equiv="Content-Security-Policy".*?>',book)[0]
    book = replace(book,policy,'<link rel="canonical" href="https://baifai.dev/prover/reader/">'
                   '<link rel="icon" href="/assets/mark.svg"><script src="/assets/theme.js"></script>')
    book = replace(book,'<strong>BAIFAI <em>Reader</em></strong>',
                   '<a href="/prover/" aria-label="Back to BAIFAI Prover">← BAIFAI <em>Reader</em></a>')
    write(dest/'reader/style.css',styles)
    write(dest/'reader/app.js',script)
    write(dest/'reader/index.html',book)
    return rows


def journal(rows):
    sections = [(5,'Start with 300'),(13,'Keep the lowest seven bits'),
                (25,'Write AC'),(36,'Continue with 2'),(47,'Write 02'),(51,'Join the bytes and return')]
    html = []
    first = 1
    for end, title in sections:
        group = rows[first-1:end]
        items = ''.join(f'<li><code>{escape(r["source"])}</code><span>{escape(r["english"])}</span></li>'
                        for r in group)
        opened = ' open' if first == 1 else ''
        html.append(f'<details{opened}><summary><span>Rows {first}–{end}</span>{title}</summary>'
                    f'<ol start="{first}">{items}</ol></details>')
        first=end+1
    return '\n'.join(html)


def landing(home, rows):
    # Reuse the public site's header, search dialog and footer without executing its builder.
    head, body = home.split('<main id="main">')
    footer = body.split('</main>')[1]
    head = re.sub(r'<title>.*?</title>', '<title>BAIFAI Prover — Check the compiler by hand</title>', head)
    head = re.sub(r'(<meta (?:name="description"|property="og:description") content=")[^"]+"',
                  r'\1Read BAIFAI in English, check a calculation on paper or download the compiler and Prover."', head)
    head = re.sub(r'(<meta property="og:title" content=")[^"]+"', r'\1BAIFAI Prover"', head)
    head = head.replace('"https://baifai.dev/"','"https://baifai.dev/prover/"')
    head = replace(head,'</head>','<meta name="author" content="Tom Maciejewski">\n'
                  '<link rel="stylesheet" href="/prover/prover.css">\n'
                  '<script src="/prover/prover.js" defer></script>\n</head>')
    html = (HERE/'prover.html').read_text()
    arrow = re.search('<svg [^>]*class="icon arrow".*?</svg>',home)[0]
    download = ('<svg aria-hidden="true" class="icon down" viewBox="0 0 24 24" fill="none" '
                'stroke="currentColor" stroke-linecap="round" stroke-linejoin="round" stroke-width="1.8">'
                '<path d="M12 3v12m-5-5 5 5 5-5M4 16v4h16v-4"/></svg>')
    bits = ''.join('<div'+(' class="more"' if i==0 else '')+'>'+
                   ''.join('<span>'+b+'</span>' for b in f'{byte:08b}')+'</div>'
                   for i,byte in enumerate([172,2]))
    html = html.replace('@ARROW@',arrow).replace('@PDF@',download).replace('@BITS@',bits)
    return head+'<main id="main">'+replace(html,'@TRACE@',journal(rows))+'</main>'+footer


def integrate(base, out):
    base, out = base.resolve(), out.resolve()
    if base == out or base in out.parents or out in base.parents or out.exists():
        raise ValueError('Use a new output directory separate from the source')
    files = {key:(base/key).read_text() for key in BASE}
    if (base/'prover').exists() or '/prover/' in files['index.html']:
        raise ValueError('Start from the clean website build without Prover')
    dest = out/'prover'
    dest.mkdir(parents=True)
    for name, source in RESOURCES.items():
        shutil.copyfile(ROOT/source, dest/name)
    for name in ['prover.css','prover.js']:
        shutil.copyfile(HERE/name, dest/name)
    rows = online_reader(dest)
    home = files['index.html']
    write(dest/'index.html',landing(home,rows))
    arrow = re.search('<svg [^>]*class="icon arrow".*?</svg>',home)[0]
    marker = '<section class="principles">'
    feature = ('<section class="wrap deeper" id="prover"><div><h2>BAIFAI Prover</h2>'
               '<p>Read 182 compiler functions in plain English. Step through seven recorded runs '
               'or check a calculation on paper.</p>'
               '<p><strong>Tom Maciejewski</strong> (tom@certXiv.org) created and developed both '
               'BAIFAI and BAIFAIProver. Both are available under the '
               '<a class="textlink" href="/prover/#license">MIT License</a>.</p>'
               f'<p><a class="textlink" href="/prover/#downloads">Download and run both projects {arrow}</a>'
               f' &nbsp; <a class="textlink" href="https://github.com/tommac/BAIFAIProver">Prover on GitHub {arrow}</a></p></div>'
               f'<a class="button" href="/prover/">Explore Prover {arrow}</a></section>\n')
    before, rest = home.split(marker)
    block, after = rest.split('</section>',1)
    files['index.html'] = before + marker + block + '</section>\n' + feature + after
    nav = '<div class="toc">'
    files['docs/index.html'] = replace(files['docs/index.html'],nav,nav +
        f'<a href="/prover/"><strong>BAIFAI Prover {arrow}</strong>'
        '<span>Read instructions in English and verify a compiler calculation by hand.</span></a>')
    end = '<div class="source">'
    files['docs/verification/index.html'] = replace(files['docs/verification/index.html'],end,
        '<h2 id="compiler-audit">Check a compiler calculation</h2>'
        '<p>Use <a href="/prover/">BAIFAI Prover</a> to follow a recorded build step in English, '
        'inspect the exact bytes and print a four-page worksheet.</p>\n'+end)
    files['search.json'] = json.dumps(json.loads(files['search.json'])+PAGES,ensure_ascii=False)+'\n'
    files['llms.txt'] = files['llms.txt'].rstrip()+'\n'+''.join(
        f'- [{name}]({HOST}{url}) — {summary}\n' for name,url,summary,_ in PAGES if url != '/prover/#trace')
    files['sitemap.xml'] = replace(files['sitemap.xml'],'</urlset>',
        ''.join(f'<url><loc>{HOST}{row[1]}</loc></url>\n' for row in PAGES[:2])+'</urlset>')
    for name, body in files.items():
        write(out/name,body)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('site', type=Path, help='clean, generated BAIFAI website root (read only)')
    p.add_argument('--out', required=True, type=Path, help='new directory for the public overlay')
    a=p.parse_args()
    integrate(a.site,a.out)
    print(f'Generated {len(BASE)} discovery files and /prover/ in {a.out}')


if __name__ == '__main__':
    main()
