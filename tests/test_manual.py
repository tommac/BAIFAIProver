"""Independent seed-pilot audit tests. No recorder or compiler invocation."""

import hashlib
import os
from pathlib import Path
import shutil
import sys
import tempfile
import unittest

ROOT = Path(os.environ.get("BAIFAIPROVER_ROOT", Path(__file__).resolve().parent.parent))
sys.path.insert(0, str(ROOT / "tools"))
import manual

SEED = ROOT / "fixtures" / "seed.bf"
PILOT = Path(os.environ.get("BAIFAIPROVER_PILOT", ROOT / "output" / "pilot"))


class PilotTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.seed = SEED.read_bytes()
        cls.table = manual.seed_table(cls.seed)
        cls.expected = manual.expand(300, cls.table)[0]

    def test_both_whole_functions_and_seed_pin(self):
        for start, size in ((60216, 36 + 64), (118354, 36 + 202)):
            parts = [bytes.fromhex(manual.LAYOUT[pc]) for pc in sorted(manual.LAYOUT)
                     if start <= pc < start + size]
            self.assertEqual(b"".join(parts), self.seed[start:start + size])
        for pc in (30, 9314, 12950, 13124, 60282, 118482, 118545, 164567):
            bad = bytearray(self.seed)
            bad[pc] ^= 1
            with self.assertRaises(ValueError):
                manual.seed_table(bad)

    def test_all_256_helper_accesses(self):
        for i in range(256):
            self.assertEqual(self.table[i:i + 1], bytes([i]))
            rows, data, _, _ = manual.expand(i, self.table)
            self.assertIn(f"ENTER 60216 D1 {i}\n".encode(), rows)
            self.assertEqual(data[0], i)

    def test_boundaries_and_low_32_bits(self):
        cases = {
            0: "00", 1: "01", 127: "7f", 128: "80 01", 300: "ac 02",
            16383: "ff 7f", 16384: "80 80 01", 2**21: "80 80 80 01",
            2**28: "80 80 80 80 01", 2**32 - 1: "ff ff ff ff 0f",
            2**32: "00", 2**32 + 300: "ac 02", -1: "ff ff ff ff 0f",
            -(2**63): "00", 2**63 - 1: "ff ff ff ff 0f",
        }
        for number, text in cases.items():
            rows, data, _, count = manual.expand(number, self.table)
            self.assertEqual(data, bytes.fromhex(text))
            self.assertEqual(count, 18 * len(data) + 1)
            self.assertEqual(len(rows.splitlines()), 23 * len(data) + 5)
        self.assertEqual(manual.encode(-(2**100) + 300), bytes.fromhex("ac 02"))
        with self.assertRaises(ValueError):
            manual.expand(2**63, self.table)

    def test_every_row_is_bound(self):
        # Pin the actual original 51-row pilot independently of generated expectations.
        self.assertEqual(hashlib.sha256(self.expected).hexdigest(),
                         "f8c75c78ff94ad56fe3daa7970805c6c2ee53f5cb74110570a3266e9884ad334")
        lines = self.expected.splitlines(True)
        for i, row in enumerate(lines):
            for changed in (b"", row + row, row[:-2] + b"?\n"):
                bad = b"".join(lines[:i] + [changed] + lines[i + 1:])
                with self.assertRaises(ValueError):
                    manual.compare_rows(bad, self.expected)
        for bad in (self.expected[:-1], self.expected + b"\n", self.expected[::-1],
                    self.expected.replace(b"X1@43", b"X1@21")):
            with self.assertRaises(ValueError):
                manual.compare_rows(bad, self.expected)

    def test_recorded_pilot_and_mutations(self):
        if not PILOT.exists() and "BAIFAIPROVER_PILOT" not in os.environ:
            self.skipTest("Generate output/pilot to exercise the complete recorded directory")
        self.assertIn("ac 02, 37 steps, 51 rows", manual.audit(PILOT, 300, SEED))
        with tempfile.TemporaryDirectory() as temp:
            tmp = Path(temp)
            for name in ("compiler.bf", "input", "listing.txt", "run.json",
                         "result.json", "output.bin", "trace/000001.txt"):
                (tmp / name).parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(PILOT / name, tmp / name)
            for file in sorted(tmp.rglob("*")):
                if file.is_file():
                    original = file.read_bytes()
                    file.write_bytes(original[:-1] + bytes([original[-1] ^ 1]))
                    with self.assertRaises(ValueError, msg=str(file)):
                        manual.audit(tmp, 300, SEED)
                    file.write_bytes(original)
            with self.assertRaises(ValueError):
                manual.audit(tmp, 301, SEED)
            (tmp / "trace" / "000002.txt").write_bytes(b"")
            with self.assertRaises(ValueError):
                manual.audit(tmp, 300, SEED)


if __name__ == "__main__":
    unittest.main()
