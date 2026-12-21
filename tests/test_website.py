"""Static public build. All inputs live in this checkout or a disposable fake site."""
from html.parser import HTMLParser
import json
from pathlib import Path
import tempfile
import unittest
import xml.etree.ElementTree as ET
from website import build


class Assets(HTMLParser):
    def __init__(self, path):
        super().__init__()
        self.refs = []
        self.unsafe = []
        self.feed(path.read_text())

    def handle_starttag(self, tag, attrs):
        props = dict(attrs)
        if tag=='style' or (tag=='script' and 'src' not in props and props.get('type')!='application/json'):
            self.unsafe.append(tag)
        for key,value in attrs:
            if key=='style' or key.startswith('on'):
                self.unsafe.append(key)
            if key in ('src','href') and value.startswith('/prover/'):
                self.refs.append(value.split('?')[0].split('#')[0])


class PublicSiteTests(unittest.TestCase):
    def setUp(self):
        tmp=tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.base=Path(tmp.name)/'base'
        self.output=Path(tmp.name)/'overlay'
        for name,body in {
            'index.html':('<html><head><title>Current</title></head><body><main id="main">'
                          '<section class="principles"><svg class="icon arrow"></svg></section>'
                          '</main><footer>Original footer</footer></body></html>'),
            'docs/index.html':'<div class="toc"></div>',
            'docs/verification/index.html':'<div class="source"></div>',
            'search.json':'[["Example","/examples/","existing","entry"]]',
            'llms.txt':'Existing index\n',
            'sitemap.xml':'<urlset></urlset>',
            'unrelated.txt':'keep private',
        }.items():
            build.write(self.base/name,body)

    def test_only_scoped_public_files(self):
        original={p:p.read_bytes() for p in self.base.rglob('*') if p.is_file()}
        build.integrate(self.base,self.output)
        self.assertEqual(original,{p:p.read_bytes() for p in self.base.rglob('*') if p.is_file()})
        actual={str(p.relative_to(self.output)) for p in self.output.rglob('*') if p.is_file()}
        allowed=set(build.BASE) | {'prover/'+path for path in [
            'index.html','calculation.pdf','trace.txt','rules.txt','argument.txt','worksheet.txt',
            'lean.txt','passes.txt','prover.css','prover.js','reader/index.html','reader/style.css',
            'reader/app.js']}
        self.assertEqual(actual,allowed)
        for page in self.output.rglob('*.html'):
            parsed=Assets(page)
            self.assertEqual(parsed.unsafe,[],page)
            for ref in parsed.refs:
                path=self.output/ref[1:]
                self.assertTrue((path/'index.html' if path.is_dir() else path).is_file(),ref)
        trace=(self.output/'prover/trace.txt').read_text().splitlines()
        self.assertEqual(len(trace),51)
        page=(self.output/'prover/index.html').read_text()
        self.assertIn('Original footer',page)
        for line in trace:
            self.assertEqual(page.count('<code>'+build.escape(line)+'</code>'),1)
        self.assertIn('AC 02',page)
        self.assertTrue((self.output/'prover/calculation.pdf').read_bytes().startswith(b'%PDF'))
        self.assertEqual(json.loads((self.output/'search.json').read_text())[1:],build.PAGES)
        self.assertEqual(len(ET.parse(self.output/'sitemap.xml').getroot()),2)
        self.assertIn('https://baifai.dev/prover/',(self.output/'llms.txt').read_text())

    def test_homepage_and_downloads(self):
        build.integrate(self.base,self.output)
        home = (self.output/'index.html').read_text()
        before, feature = home.split('\n<section class="wrap deeper" id="prover">')
        feature, after = feature.split('</section>\n')
        self.assertEqual(before + after,(self.base/'index.html').read_text())
        self.assertIn('href="/prover/#downloads"',feature)
        page = (self.output/'prover/index.html').read_text()
        reader = (self.output/'prover/reader/index.html').read_text()
        for section in (feature, page, reader):
            self.assertIn('Tom Maciejewski',section)
            self.assertIn('tom@certXiv.org',section)
            self.assertIn('MIT License',section)
        for repo in ('baifai','BAIFAIProver'):
            self.assertIn(f'https://github.com/tommac/{repo}/blob/main/LICENSE',page)
        self.assertIn(build.escape((build.ROOT/'LICENSE').read_text()),reader)
        self.assertIn('id="license"',page)
        self.assertIn('id="downloads"',page)
        self.assertIn('href="https://github.com/tommac/baifai"',page)
        self.assertIn('href="https://github.com/tommac/baifai/archive/refs/heads/main.zip"',page)
        self.assertIn('target/release/baifai run examples/core.bf --json',page)
        self.assertIn('"$P" audit output/pilot',page)
        self.assertIn('href="https://github.com/tommac/BAIFAIProver"',page)
        self.assertIn('href="https://github.com/tommac/BAIFAIProver/archive/refs/heads/main.zip"',page)
        self.assertIn('cd BAIFAIProver-main',page)
        self.assertIn('cd baifai-main',page)
        self.assertIn('href="https://github.com/tommac/BAIFAIProver"',feature)
        self.assertIn('export BAIFAI_PROVER="$PWD/../BAIFAIProver-main"',page)
        self.assertIn('python3 -B verification/run.py core',page)
        self.assertEqual(page.count('class="copy"'),3)

    def test_reject_overwrite_and_conflicting_routes(self):
        for dest in (self.base,self.base/'dist',self.base.parent):
            with self.assertRaises(ValueError):
                build.integrate(self.base,dest)
        (self.base/'prover').mkdir()
        with self.assertRaises(ValueError):
            build.integrate(self.base,self.output)
        self.assertFalse(self.output.exists())
