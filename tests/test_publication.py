"""Exercise paper editions, change tracking and the concrete signed division example."""
import contextlib
import io
import json
from pathlib import Path
import os
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT/'tools'))
import bootstrap
import check_paper
import correspondence
import impact
import passes
import printing

FIX = ROOT/'fixtures'
BIN = Path(os.environ.get('BAIFAIPROVER',ROOT/'target/release/baifaiprover')).resolve()


class TestPublication(unittest.TestCase):
    def setUp(self):
        d = tempfile.TemporaryDirectory()
        self.addCleanup(d.cleanup)
        self.temp = Path(d.name)

    def cli(self, *argv):
        return subprocess.check_output([BIN, *argv], cwd=ROOT)

    def test_impact_and_pool_expansion(self):
        old = (FIX/'seed.wire.json').read_bytes()
        new = (FIX/'current.bf2.json').read_bytes()
        change = impact.impact(old, new)
        self.assertEqual((len(change['added']),len(change['direct_changes']),
                          len(change['transitive_callers'])), (3,10,7))
        self.assertIn('selfhost.compile_wire_to_bf', change['transitive_callers'])
        self.assertEqual(change['proofs_automatically_transferred'], [])
        empty = impact.impact(new, bootstrap.expand(new))
        for k in ('added','removed','direct_changes','transitive_callers','changed_ids'):
            self.assertEqual(empty[k], [])

    def test_five_division_paths(self):
        raw = correspondence.encode((FIX/'safe_div.wire.json').read_bytes())
        self.assertEqual(raw[92:284], (FIX/'showcase.bf').read_bytes()[3927:4119])
        module = self.temp/'safe.bf'
        module.write_bytes(raw)
        for i,(a,b,want) in enumerate([(-7,3,-2),(7,-3,-2),(9,0,42),
                                        (-123,-1,123),(-2**63,-1,42),(-2**63,1,-2**63)]):
            rec = self.temp/str(i)
            actual = self.cli('record',module,'--entry','safe_div','--arg',str(a),
                              '--arg',str(b),'--arg','42','--out',rec)
            self.assertEqual(self.cli('check',rec),actual)
            self.assertEqual(json.loads(actual)['value'],str(want))

    def test_paper_tampering(self):
        rec = self.temp/'record'
        edition = self.temp/'edition'
        self.cli('record', FIX/'core.bf','--entry','math.abs','--arg','-5','--out',rec)
        src = FIX/'core.wire.json'
        self.cli('print', rec, '--compiler-source',src,'--out',edition)
        with contextlib.redirect_stdout(io.StringIO()):
            check_paper.audit(rec,edition,src)
        for key in ['01-rules','02-source','02-config','03-code','03-mapping',
                    '04-000001','05-result','06-README','CONTENTS']:
            path = edition/(key+'.txt')
            data = path.read_bytes()
            with self.subTest(section=key), self.assertRaises(ValueError):
                path.write_bytes(data[:-2] + b'!\n')
                check_paper.audit(rec,edition,src)
            path.write_bytes(data)
        (edition/'05-bytes.txt').write_bytes(b'unexpected')
        with self.assertRaisesRegex(ValueError,'unexpected'):
            check_paper.audit(rec,edition)
        (edition/'01-rules.txt').unlink()
        with self.assertRaisesRegex(ValueError,'01-rules'):
            check_paper.audit(rec,edition)

    def test_text_notation(self):
        self.assertEqual(list(printing.display('128⁴ 128ᵏ⁻¹ 2³² 2⁶⁴')),['128^4 128^(k-1) 2^32 2^64'])
        trace = self.temp/'trace'
        data = ('1 HALT ' + '–'*100 + '\\x20\\\n').encode()
        trace.write_bytes(data)
        text = '\n'.join(printing.trace_lines(trace))+'\n'
        self.assertTrue(all(len(line)<=108 for line in text.splitlines()))
        self.assertEqual(check_paper.unescape(text.encode()),data)
        self.assertEqual(list(printing.dump(b'')),['00000000  '])

    def test_pass_endpoints(self):
        rec = self.temp/'record'
        self.cli('record', FIX/'seed.bf',FIX/'core.wire.json','--out',rec,'--compress')
        self.assertEqual((rec/'output.bf').read_bytes(),(FIX/'core.bf').read_bytes())
        report=passes.index(rec)
        self.assertIn('Rows 4 to ',report)
        for name in passes.NAMES:
            self.assertIn(name,report)
        scan=passes.Passes(rec)
        scan.feed(b'4 ENTER 103448 D1 X123@0\n')
        with self.assertRaisesRegex(ValueError,'four outer calls'):
            scan.text()


if __name__ == '__main__':
    unittest.main()
