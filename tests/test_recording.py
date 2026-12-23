"""Port of tests/recording.rs exercising record, check, resume, inspect, and failure receipts."""
import json
import os
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
BIN = Path(os.environ.get('BAIFAIPROVER', ROOT / 'target/release/baifaiprover')).resolve()
SEED = 'fixtures/seed.bf'
CORE = 'fixtures/core.bf'


class RecordingTests(unittest.TestCase):
    def make_temp_dir(self):
        d = tempfile.TemporaryDirectory(prefix='baifaiprover-test-')
        self.addCleanup(d.cleanup)
        return Path(d.name)

    def run_cli(self, args, expected_status):
        proc = subprocess.run(
            [str(BIN), *[str(a) for a in args]],
            cwd=ROOT,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
        )
        self.assertEqual(
            proc.returncode,
            expected_status,
            f'{args!r} exited with {proc.returncode} (expected {expected_status}): '
            f'{proc.stderr.decode("utf-8", "replace")}',
        )
        return proc.stdout.decode('utf-8')

    def call_record(self, temp_dir, module, name, extra_args, expected_status):
        # record requires a new directory
        if temp_dir.exists():
            temp_dir.rmdir()
        cmd = ['record', module, '--entry', name, '--out', str(temp_dir), *extra_args]
        out = self.run_cli(cmd, expected_status)
        self.assertEqual(out, self.run_cli(['check', str(temp_dir)], 0))
        return json.loads(out)

    def test_actual_byte_helper_boundaries(self):
        cases = [
            ('0', '00'),
            ('127', '7f'),
            ('128', '8001'),
            ('300', 'ac02'),
            ('16384', '808001'),
            ('-1', 'ffffffff0f'),
            ('4294967296', '00'),
            ('-9223372036854775808', '00'),
        ]
        for x, want in cases:
            with self.subTest(x=x):
                t = self.make_temp_dir()
                r = self.call_record(t, SEED, 'bin.uleb128', ['--arg', x], 0)
                raw = (t / 'output.bin').read_bytes()
                self.assertEqual(raw.hex(), want)
                self.assertEqual(r['steps'], 18 * len(raw) + 1)
                self.assertEqual(r['rows'], 23 * len(raw) + 5)
                if x == '300':
                    self.assertEqual(
                        (t / 'trace/000001.txt').read_bytes(),
                        (ROOT / 'formal/BAIFAIProver/pilot-300.txt').read_bytes(),
                    )

    def test_failures_are_records_not_returns(self):
        for extra, expected in [
            (['--max-steps', '36'], 'E_RESOURCE'),
            (['--max-depth', '1'], 'E_RESOURCE'),
        ]:
            with self.subTest(extra=extra):
                t = self.make_temp_dir()
                r = self.call_record(t, SEED, 'bin.uleb128', ['--arg', '300', *extra], 1)
                self.assertEqual(r['status'], 'failed')
                self.assertEqual(r['value'], expected)
                self.assertFalse((t / 'output.bin').exists())

        t = self.make_temp_dir()
        r = self.call_record(t, CORE, 'math.abs', ['--arg', '-9223372036854775808'], 1)
        self.assertEqual(r['value'], 'E_PRECONDITION')

    def test_checks_loops_recursive_frames_and_contracts(self):
        for name, n, want in [
            ('math.abs', '-9', '9'),
            ('math.sum_to', '100', '5050'),
            ('math.factorial', '5', '120'),
        ]:
            with self.subTest(name=name):
                t = self.make_temp_dir()
                r = self.call_record(t, CORE, name, ['--arg', n], 0)
                self.assertEqual(r['value'], want)
                self.assertGreater(r['contract_steps'], 0)

    def test_refuses_changed_inputs_volume_and_receipt(self):
        t = self.make_temp_dir()
        self.call_record(t, SEED, 'bin.uleb128', ['--arg', '300'], 0)
        for rel in [
            'trace/000001.txt',
            'input',
            'compiler.bf',
            'listing.txt',
            'output.bin',
            'run.json',
            'result.json',
        ]:
            with self.subTest(file=rel):
                p = t / rel
                old = p.read_bytes()
                b = bytearray(old)
                b[len(b) // 2] ^= 1
                mutated = bytes(b)
                p.write_bytes(mutated)
                self.run_cli(['check', str(t)], 2)
                self.assertEqual(p.read_bytes(), mutated)
                p.write_bytes(old)

        (t / 'trace/000002.txt').write_bytes(b'extra')
        self.run_cli(['check', str(t)], 2)

    def test_can_resume_only_consistent_prefix(self):
        t = self.make_temp_dir()
        self.call_record(t, SEED, 'bin.u8', ['--arg', '-1'], 0)
        self.run_cli(['resume', str(t)], 2)

        p = t / 'trace/000001.txt'
        saved = p.read_bytes()
        (t / 'result.json').unlink()

        later = t / 'trace/000002.txt'
        p.rename(later)
        self.run_cli(['resume', str(t)], 2)
        self.assertFalse(p.exists())

        later.rename(p)
        p.write_bytes(b'truncated')
        self.run_cli(['resume', str(t)], 2)

        p.rename(t / 'trace/partial')
        self.run_cli(['resume', str(t)], 0)
        self.run_cli(['check', str(t)], 0)
        self.assertEqual(p.read_bytes(), saved)

    def test_guest_compiles_real_wire_and_rejects_malformed_input(self):
        t = self.make_temp_dir()
        output = t / 'out'
        self.run_cli(['record', SEED, 'fixtures/core.wire.json', '--out', str(output)], 0)
        self.run_cli(['check', str(output)], 0)
        self.assertEqual((output / 'output.bf').read_bytes(), (ROOT / CORE).read_bytes())
        self.assertEqual(len(list((output / 'trace').iterdir())), 2)

        (output / 'trace/000002.txt').unlink()
        self.run_cli(['check', str(output)], 2)

        bad = t / 'bad'
        bad.write_bytes(b'{')
        bad_dir = t / 'reject'
        r = json.loads(self.run_cli(['record', SEED, str(bad), '--out', str(bad_dir)], 1))
        self.assertEqual(r['status'], 'rejected')
        self.run_cli(['check', str(bad_dir)], 0)
        self.assertFalse((bad_dir / 'output.bf').exists())

    def test_bogus_certificate_flags_give_no_proof_credit(self):
        t = self.make_temp_dir()
        raw = bytearray((ROOT / SEED).read_bytes())
        raw[8] = 4
        marked = t / 'marked.bf'
        marked.write_bytes(bytes(raw))
        rec = t / 'record'
        r = json.loads(
            self.run_cli(
                ['record', str(marked), '--entry', 'bin.u8', '--arg', '0', '--out', str(rec)],
                1,
            )
        )
        self.assertEqual(r['value'], 'E_UNSUPPORTED_CERTIFICATES')

    def test_inspect_and_compressed_volumes(self):
        out = self.run_cli(['inspect', SEED], 0)
        self.assertTrue(
            out.startswith(
                '169121 bytes, 179 nodes, 180 aliases, SHA256 '
                'be62f1b7813237eea17bd6c919c455e08908b1d27550ae9c3607e8a5056f240b\n'
            )
        )
        t = self.make_temp_dir()
        dest = t / 'compressed'
        self.run_cli(
            ['record', SEED, 'fixtures/core.wire.json', '--compress', '--out', str(dest)],
            0,
        )
        self.run_cli(['check', str(dest)], 0)
        self.assertEqual(
            sorted(p.name for p in (dest / 'trace').iterdir()),
            ['000001.txt.zst', '000002.txt.zst'],
        )


if __name__ == '__main__':
    unittest.main()
