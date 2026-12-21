"""Cross-check the English guide against source paths, physical offsets and replayed runs."""
from pathlib import Path
import html
import json
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'tools'))
import explain
import trace_words

FIX = ROOT/'fixtures'
BIN = Path(explain.engine())


class ReaderTests(unittest.TestCase):
    def setUp(self):
        work = tempfile.TemporaryDirectory()
        self.addCleanup(work.cleanup)
        self.path = Path(work.name)

    def test_every_compiler_node_and_statement(self):
        seen=set()
        for source,count in [('current.bf2.json',182),('seed.wire.json',179)]:
            data = (FIX/source).read_bytes()
            doc = explain.load(FIX/source)
            nodes=json.loads(data)['declarations']
            self.assertEqual(len(doc['functions']),count)
            for f,node in zip(doc['functions'],nodes):
                self.assertEqual(f['name'],node['bind'])
                self.assertEqual(f['basis'],'Guide for this exact node')
                self.assertEqual(len(f['inputs']),len(node.get('in',[])))
                seen.add(f['key'])
                expected=sum(len(b['i'])+1 for k in explain.REGIONS for b in node.get(k,{}).get('b',[]))
                self.assertEqual(sum(s['op']!='block' for s in f['steps']),expected)
                for s in f['steps']:
                    self.assertTrue(f['start']<=s['start']<s['end']<=f['end'])
                    self.assertTrue(s['english'])
                    self.assertIn(s['path'].split('.')[0],f['path'])
            self.assertEqual(explain.find(doc,'selfhost.compile_wire_to_bf')['calls'],
                             ['wire.parse_document','hash.integrate_wire_doc','check.check_module','bf.encode_module'])
        self.assertEqual(seen,set(json.loads((ROOT/'tools/guide.json').read_text())))

    def test_coordinates_and_aliases(self):
        doc=explain.load(FIX/'seed.wire.json',FIX/'seed.bf')
        self.assertTrue(doc['matched'])
        f=explain.find(doc,'bin.uleb128')
        row=next(s for s in f['steps'] if s['start']==118446)
        self.assertEqual(row['end'],118453)
        self.assertEqual(json.loads(row['source']),[5,'bit_and','%2',127])
        self.assertEqual(f['calls'],['bin.u8'])
        self.assertIn('seven bits',f['summary'])
        self.assertEqual(explain.find(doc,'vm.kv_u')['name'],'ir.op_u')
        with self.assertRaises(ValueError):
            explain.load(FIX/'core.wire.json',FIX/'seed.bf')

    def test_changed_body_never_inherits_a_summary(self):
        raw=json.loads((FIX/'safe_div.wire.json').read_bytes())
        raw['declarations'][0]['body']['b'][0]['i'][0][1]='lt'
        altered=explain.describe_wire(json.dumps(raw).encode())['functions'][0]
        self.assertEqual(altered['basis'],'Structure only')
        self.assertNotIn('fallback',altered['summary'])

    def test_hex_call_targets_ignore_case(self):
        data=json.loads((FIX/'core.wire.json').read_bytes())
        count=0
        for node in data['declarations']:
            for ins in explain.wire.instructions(node):
                if ins[1]=='call' and ins[2].startswith('#'):
                    ins[2]=ins[2].upper()
                    count+=1
        self.assertGreater(count,0)
        doc=explain.describe_wire(json.dumps(data).encode(),(FIX/'core.bf').read_bytes())
        self.assertIn('math.factorial',explain.find(doc,'test.arithmetic')['calls'])

    def test_sparse_registers_and_effective_shift_in_recording(self):
        block={'i':[[19,'shl',1,65],[27,'neg','%19']],'t':['ret','%27']}
        node={'bind':'shift','k':'fn','out':'i64','body':{'b':[block]}}
        data={'ir_version':2,'name':'simple','declarations':[node]}
        src=self.path/'shift.json'
        src.write_text(json.dumps(data))
        image=self.path/'shift.bf'
        image.write_bytes(explain.wire.encode(src.read_bytes()))
        doc=explain.load(src,image)
        rec=self.path/'record'
        subprocess.run([BIN,'record',image,'--entry','shift','--out',rec],check=True,capture_output=True)
        trace_words.attach(doc,rec,BIN,1,100)
        rows=explain.find(doc,'shift')['run']['rows']
        self.assertIn('1 (65 modulo 64) gives 2',rows[2]['english'])
        self.assertIn('Source %19 is register %0',rows[2]['english'])
        self.assertIn('Source %27 is register %1',rows[3]['english'])
        self.assertIn('holds -2',rows[3]['english'])
        block['dec']=-1
        f=explain.describe_wire(json.dumps(data).encode())['functions'][0]
        self.assertIn('inactive',f['steps'][0]['english'])

    def test_trace_and_tampering(self):
        rec=self.path/'record'
        subprocess.run([BIN,'record',FIX/'core.bf','--entry','math.factorial','--arg','5','--out',rec],
                       stdout=subprocess.DEVNULL,check=True)
        doc=explain.load(FIX/'core.bf')
        name=trace_words.attach(doc,rec,BIN,103,112)
        run=explain.find(doc,name)['run']
        self.assertEqual(run['total'],112)
        self.assertEqual(len(run['rows']),10)
        self.assertIn('5 × 24 gives 120',run['rows'][2]['english'])
        trace=rec/'trace/000001.txt'
        trace.write_bytes(trace.read_bytes().replace(b'mul 5 24',b'mul 5 25'))
        result=subprocess.run([BIN,'explain',FIX/'core.wire.json','--record',rec],capture_output=True)
        self.assertNotEqual(result.returncode,0)
        self.assertEqual(result.stdout,b'')

    def test_safe_html_and_precise_integers(self):
        text=explain.render_html([dict(title='</script><img onerror=alert(1)>')],'test')
        self.assertNotIn('</script><img',text)
        sample=explain.load(FIX/'core.bf')
        self.assertIn('-9223372036854775808',explain.find(sample,'math.abs')['source'])

    def test_reader_includes_license_without_changing_source(self):
        text = explain.render_html([dict(title='@@LICENSE@@')],'test')
        self.assertIn(html.escape((ROOT/'LICENSE').read_text()),text)
        self.assertIn('"title":"@@LICENSE@@"',text)

    def test_compact_and_json_cli(self):
        out=self.path/'guide.json'
        cmd=[BIN,'explain',FIX/'reading.bfc','--function','safe_div','--out',out]
        subprocess.run(cmd,check=True,capture_output=True)
        f,=json.loads(out.read_text())['functions']
        self.assertEqual(f['line'],8)
        self.assertIn('division by zero',f['summary'])
        self.assertNotEqual(subprocess.run(cmd,capture_output=True).returncode,0)
        self.assertNotEqual(subprocess.run([BIN,'explain',FIX/'reading.bfc','--binary',FIX/'core.bf'],
                                           capture_output=True).returncode,0)


if __name__ == '__main__':
    unittest.main()
