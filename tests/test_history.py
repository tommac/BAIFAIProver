"""Offline tests for history.py. A tiny local Git fixture needs no account or network."""

import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
import zlib

SCRIPT = Path(__file__).resolve().with_name("history.py")
if not SCRIPT.exists():
    SCRIPT = SCRIPT.parent.parent / "tools" / "history.py"


class HistoryTests(unittest.TestCase):
    def object(self, kind, data):
        raw = f"{kind} {len(data)}\0".encode() + data
        oid = hashlib.sha1(raw).hexdigest()
        dest = self.repo / ".git" / "objects" / oid[:2] / oid[2:]
        dest.parent.mkdir(exist_ok=True)
        dest.write_bytes(zlib.compress(raw))
        return oid

    def commit(self, files, *parents):
        def tree(entries):
            rows = []
            for name, entry in sorted(entries.items()):
                if isinstance(entry, dict):
                    mode, oid = "40000", tree(entry)
                else:
                    mode, data = entry
                    oid = self.object("blob", data)
                rows.append(f"{mode} {name}\0".encode() + bytes.fromhex(oid))
            return self.object("tree", b"".join(rows))

        headers = [f"tree {tree(files)}"] + [f"parent {parent}" for parent in parents]
        return self.object("commit", ("\n".join(headers) + "\n\nSample <title>\n").encode())

    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.repo = self.root / "checkout"
        git = self.repo / ".git"
        (git / "refs").mkdir(parents=True)
        (git / "objects").mkdir()
        self.start = self.commit({"old file": ("100644", b"a\r\nb")})
        src = {"src": {"vm.rs": ("100644", b"source\n")}}
        binary = {"run": ("100755", b"\0\xff")}
        self.left = self.commit(src, self.start)
        self.right = self.commit(binary, self.start)
        self.tip = self.commit({**src, **binary}, self.left, self.right)
        (git / "HEAD").write_text(self.tip + "\n")
        (self.repo / "untracked").write_text("must remain untouched")
        self.arc = self.root / "archive"

    def cli(self, *args, error=None):
        p = subprocess.run([sys.executable, str(SCRIPT), *args], capture_output=True, text=True)
        if error:
            self.assertNotEqual(p.returncode, 0)
            self.assertIn(error, p.stderr)
        else:
            self.assertEqual(p.returncode, 0, p.stderr)
        return p.stdout

    @staticmethod
    def contents(root):
        return {p.relative_to(root): p.read_bytes() for p in root.rglob("*") if p.is_file()}

    def test_every_parent_deterministic_read_only_and_offline(self):
        before = self.contents(self.repo)
        self.cli("--repo", self.repo, "--out", self.arc)
        again = self.root / "again"
        self.cli("--repo", self.repo, "--revision", self.tip, "--out", again)
        self.assertEqual(self.contents(self.arc), self.contents(again))
        self.assertEqual(self.contents(self.repo), before)
        self.repo.rename(self.root / "moved")
        self.cli("--verify", self.arc, "--revision", self.tip)
        self.cli("--verify", self.arc, "--revision", self.left, error="expected tip")
        data = json.loads((self.arc / "history.json").read_text())
        self.assertEqual(data["coverage"]["commits"], 4)
        self.assertEqual(data["coverage"]["parent_edges"], 4)
        self.assertEqual(data["coverage"]["proofs_checked"], 0)
        self.assertTrue(all(c["replay"] == "not_run" for c in data["commits"]))
        self.assertEqual(data["commits"][0]["comparisons"][0]["parent"], None)
        self.assertEqual(data["commits"][1]["comparisons"][0]["changes"][0]["change"], "delete")
        merge = data["commits"][-1]
        self.assertEqual([e["parent"] for e in merge["comparisons"]], [self.left, self.right])
        self.assertEqual(set(merge["obligations"]), {"execution", "safety", "scope"})
        self.assertNotIn("<title>", (self.arc / "HISTORY.md").read_text())
        restored = self.root / "restored"
        self.cli("--restore", self.arc, "--out", restored)
        self.assertEqual(self.contents(restored), {Path("src/vm.rs"): b"source\n", Path("run"): b"\0\xff"})
        self.assertTrue(os.access(restored / "run", os.X_OK))
        early = self.root / "early"
        self.cli("--restore", self.arc, "--revision", self.start[:8], "--out", early)
        self.assertEqual(self.contents(early), {Path("old file"): b"a\r\nb"})
        self.cli("--restore", self.arc, "--out", early, error="File exists")

    def test_check_each_kind_of_tampering_before_restoring(self):
        self.cli("--repo", self.repo, "--out", self.arc)
        dest = self.root / "dest"
        for name in ("history.json", "HISTORY.md", "objects/" + self.start,
                     next((self.arc / "changes").iterdir()).relative_to(self.arc)):
            path = self.arc / name
            original = path.read_bytes()
            path.write_bytes(original + b" ")
            self.cli("--restore", self.arc, "--out", dest,
                     error="incorrect" if str(name).startswith("objects") else "mismatch")
            self.assertFalse(dest.exists())
            path.write_bytes(original)

    def test_refuses_unsafe_paths_and_incomplete_history(self):
        self.cli("--repo", self.repo, "--out", self.repo / "bad", error="must be outside")
        self.assertFalse((self.repo / "bad").exists())
        for n, (name, mode, error) in enumerate([
            ("..", "100644", "unsupported path"),
            ("bad/file", "100644", "unsupported path"),
            (".GIT", "100644", "unsupported path"),
            ("symlink", "120000", "unsupported Git mode"),
            ("submodule", "160000", "unsupported Git mode"),
        ]):
            rev = self.commit({name: (mode, b"bad")})
            self.cli("--repo", self.repo, "--revision", rev, "--out", self.root / str(n), error=error)
        missing_parent = self.commit({}, "0" * 40)
        self.cli("--repo", self.repo, "--revision", missing_parent, "--out", self.arc,
                 error="Complete local ancestry")
        self.assertFalse((self.arc / "history.json").exists())


if __name__ == "__main__":
    unittest.main()
