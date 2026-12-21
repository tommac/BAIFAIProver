"""Run with python3 -B test_correspondence.py. Set BAIFAI_REPO for pinned Git tests."""
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import correspondence as c
import bootstrap


# A symbolically linked, reordered variant of the pinned io example, without IDs.
IO = b'''{
  "ir_version":2,"name":"examples/io","declarations":[
    {"bind":"io.greet","k":"fn","in":["str"],"out":"unit","eff":["clock","io.out"],
     "body":{"b":[{"p":[],"i":[[11,"const_str","hello "],[12,"str_concat","%11","$0"],
             [13,"emit","%12"],[14,"clock_now"],[15,"emit","%14"]],"t":["ret",null]}]}},
    {"bind":"test.greeting","k":"test","in":[],"out":"unit","eff":["io.out"],
     "mocks":{"clock":[1700000000]},
     "body":{"b":[{"p":[],"i":[[0,"const_str","swarm"],[1,"call","@io.greet","%0"],
             [2,"str_len","%0"],[3,"eq","%2",5],[4,"assert","%3"]],"t":["ret",null]}]}}
  ]}'''
IO_DIGEST = '678d53d8a241d08804246defb4e52327f9524bcc0719964467eeb922d144e770'
COMPILER_DIGEST = '4542965b0d9f24e64b836ee3ffa89f052a994f8381b8c882ae52fd8ca6906fe0'


class CorrespondenceTests(unittest.TestCase):
    def test_known_output_from_symbolic_wire(self):
        binary = c.encode(IO)
        self.assertEqual(hashlib.sha256(binary).hexdigest(), IO_DIGEST)
        model, rows = c.verify(IO, binary)
        self.assertEqual(model.program_id,
                         '0aa1b1702f9be3b05101993b02d6250e2dc0e2a2e274416a1214f4f4aa0d32d7')
        self.assertEqual(len(model.ids), 2)
        self.assertEqual(sum(len(data) for _, data in rows), len(binary))
        pooled = IO.replace(b'"ir_version":2', b'"ir_version":2,"type_pool":["str"]')
        self.assertEqual(c.encode(pooled.replace(b'"in":["str"]', b'"in":[0]')), binary)

    def test_ledger_recovers_all_bytes_and_offsets(self):
        binary = c.encode(IO)
        ledger = c.report(IO, binary).split('Byte ledger  |')[1]
        hex_rows = re.findall(r'^    ([a-f0-9]+)$', ledger, flags=re.MULTILINE)
        self.assertEqual(bytes.fromhex(''.join(hex_rows)), binary)
        previous = 0
        for start, end in re.findall(r'^(\d+)\.\.(\d+)', ledger, flags=re.MULTILINE):
            self.assertEqual(int(start), previous)
            self.assertGreater(int(end), previous)
            previous = int(end)
        self.assertEqual(previous, len(binary))

    def test_modified_instruction_valid_checksum(self):
        binary = bytearray(c.encode(IO))
        # Change the assertion predicate from equality to inequality.
        at = binary.index(bytes.fromhex('032007020305')) + 1
        binary[at] = 0x21
        binary[16:48] = hashlib.sha256(binary[48:]).digest()
        with self.assertRaisesRegex(ValueError, f'byte {at} '):
            c.verify(IO, binary)

    def test_modified_but_consistent_artifact(self):
        changed = IO.replace(b'hello ', b'world ')
        with self.assertRaises(ValueError):
            c.verify(IO, c.encode(changed))
        with self.assertRaises(ValueError):
            c.verify(changed, c.encode(IO))

    def test_no_unchecked_bytes(self):
        binary = c.encode(IO)
        for i in (0, 7, 8, 10, 12, 16, 50, 103, 190, len(binary) - 1):
            with self.subTest(i=i), self.assertRaises(ValueError):
                c.verify(IO, binary[:i] + bytes([binary[i] ^ 1]) + binary[i+1:])
        for bad in (b'', binary[:-1], binary + b'\x00'):
            with self.assertRaises(ValueError):
                c.verify(IO, bad)

    def test_malformed_or_unsupported_rejected(self):
        for before, after in (
            (b'"ir_version":2', b'"ir_version":1,"ir_version":2'),
            (b'"ir_version":2', b'"ir_version":2,"partial":true'),
            (b'"ir_version":2', b'"ir_version":2,"program_id":"wrong"'),
            (b'"k":"fn"', b'"k":"fn","node_id":"wrong"'),
            (b'"k":"fn"', b'"k":"fn","cert":{"status":"proven"}'),
            (b'"str_concat"', b'"unknown"'),
            (b'"%11"', b'"%85"'),
            (b'@io.greet', b'@missing'),
            (b'[12,"str_concat"', b'[11,"str_concat"'),
            (b'[0,"const_str"', b'[false,"const_str"'),
            (b'1700000000', b'9223372036854775808'),
            (b'"in":["str"]', b'"in":[34]'),
        ):
            with self.subTest(after=after), self.assertRaises(ValueError):
                c.encode(IO.replace(before, after))

    def test_leb_boundaries(self):
        for value, expected in ((0, '00'), (63, '3f'), (64, 'c000'), (-64, '40'), (-65, 'bf7f'),
                                (-2**63, '80' * 9 + '7f'), (2**63-1, 'ff' * 9 + '00')):
            self.assertEqual(c.leb(value, True).hex(), expected)
        self.assertEqual(c.leb(128).hex(), '8001')
        self.assertEqual(c.leb(2**32 - 1).hex(), 'ffffffff0f')

    def test_cli(self):
        with tempfile.TemporaryDirectory() as tmp:
            src, binary, out = [Path(tmp) / f for f in ('io.json', 'io.bf', 'io.txt')]
            src.write_bytes(IO)
            cmd = [sys.executable, '-B', c.__file__, str(src)]
            subprocess.run(cmd + ['--emit', binary, '--out', out], check=True, capture_output=True)
            self.assertIn('generated from source only', out.read_text())
            subprocess.run(cmd + [binary, '--out', out], check=True, capture_output=True)
            self.assertIn('match exactly', out.read_text())
            for args in ([binary, '--emit', binary], ['--emit', src], [binary, '--out', binary]):
                self.assertNotEqual(subprocess.run(cmd + args, capture_output=True).returncode, 0)
            self.assertEqual(src.read_bytes(), IO)

    def test_pinned_inputs(self):
        for edition in ('archived','current'):
            rev, files = bootstrap.bundled(edition)
            if os.environ.get('BAIFAI_REPO'):
                self.assertEqual(files, bootstrap.pinned(os.environ['BAIFAI_REPO'],rev))
        for name in ('core', 'io', 'holes', 'raytracer', 'seed'):
            with self.subTest(name=name):
                src, binary = files[name+'.json'], files[name+'.bf']
                model, _ = c.verify(src, binary)
                self.assertEqual(c.encode(src), binary)
                if name == 'seed':
                    self.assertEqual((len(model.ids), len(model.aliases), len(binary)), (179, 180, 169121))
                    self.assertEqual(set(model.groups['vm.invoke_fn']), {'vm.invoke_fn', 'vm.eval_region'})
                if name == 'core':
                    altered = json.loads(src)
                    altered['declarations'][0]['body']['b'][0]['i'][0][1] = 'gt'
                    with self.assertRaisesRegex(ValueError, 'node_id mismatch'):
                        c.encode(json.dumps(altered).encode())
        src = files['source.json']
        binary = c.encode(src)
        self.assertEqual(len(binary), 171823)
        self.assertEqual(hashlib.sha256(binary).hexdigest(), COMPILER_DIGEST)


if __name__ == '__main__':
    unittest.main()
