#!/usr/bin/env python3
"""Build nine pinned historical Rust assemblers offline and compare their outputs."""

import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parent.parent
REVISIONS = (
    "581167ae10b3c644dd1c617218e279e5ebd73080",
    "e66bf62481bbfc247c5fa77ce3584a4402d211fa",
    "09ac5556998ff9fd8908bd97f5d5bf4808c6364c",
    "2e77f908e566b4287ee84f00f3087886f0391cbb",
    "518a0e4db754e785117eb3e1bfc7e2ddffa2a4b2",
    "8a48fabf3a9cde94c205569286c2a66330f01dd7",
    "92054d7585a73d4b097bd2fd422bffffcf3c63d6",
    "c3716bd3fb1e9a69dfb2fb1a3dcb9ed0d79c6f92",
    "2184a5460c33cbfae1d86293f8a9c310427fb6c0",
)
LOCK = "c73459612618ed4548d7acbfaee07f7b969297355d5653d16e332a66ae646c12"
MANIFEST = "23776fd0b99101609d2e921584afd67255e1e309dd67ee4c64f50fb428584a72"
CURRENT = "4542965b0d9f24e64b836ee3ffa89f052a994f8381b8c882ae52fd8ca6906fe0"
BUILD = ["cargo", "build", "--locked", "--offline", "--release", "-j", "2",
         "--message-format=json-render-diagnostics"]


def require(ok, message):
    if not ok:
        raise ValueError(message)


def digest(raw):
    return hashlib.sha256(raw).hexdigest()


def run(args, cwd, env, timeout=300):
    proc = subprocess.run(args, cwd=cwd, env=env, timeout=timeout, stdin=subprocess.DEVNULL,
                          stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if proc.returncode:
        raise ValueError(f"{args[0]} exited {proc.returncode}: {(proc.stderr or proc.stdout)[-1600:]}")
    return proc.stdout


def private_env(work, lock):
    # Only copy the public sparse index and the locked .crate files already present.
    # Never import credentials, wrappers, compiler flags, user config or cached build products.
    registry = Path(os.environ.get("CARGO_HOME", Path.home() / ".cargo")) / "registry"
    cache = work / "cargo" / "registry"
    indexes = list((registry / "index").glob("index.crates.io-*"))
    require(indexes, "missing offline crates.io index")
    packages = re.findall(r'name = "([^"]+)"\nversion = "([^"]+)"\nsource = "[^"]+"\nchecksum = "([0-9a-f]+)"', lock)
    for index in indexes:
        shutil.copytree(index, cache / "index" / index.name)
        dest = cache / "cache" / index.name
        dest.mkdir(parents=True)
        for name, version, pin in packages:
            path = registry / "cache" / index.name / f"{name}-{version}.crate"
            if path.is_file():
                raw = path.read_bytes()
                require(digest(raw) == pin, f"unexpected crate contents for {name}")
                (dest / path.name).write_bytes(raw)
    env = dict(PATH=os.environ["PATH"], HOME=str(work), TMPDIR=str(work), CARGO_NET_OFFLINE="true",
               CARGO_HOME=str(work / "cargo"), CARGO_TARGET_DIR=str(work / "target"),
               RUSTUP_HOME=str(os.environ.get("RUSTUP_HOME", Path.home() / ".rustup")),
               RUSTUP_AUTO_INSTALL="0", LC_ALL="C")
    if "RUSTUP_TOOLCHAIN" in os.environ:
        env["RUSTUP_TOOLCHAIN"] = os.environ["RUSTUP_TOOLCHAIN"]
    return env


def restore(work, history):
    tool = Path(__file__).resolve().with_name("history.py")
    cmd = [sys.executable, "-B", str(tool)]
    run(cmd + ["--verify", history, "--revision", REVISIONS[-1]], work, None)
    index = json.loads((history / "history.json").read_bytes())
    require(tuple(c["commit"] for c in index["commits"]) == REVISIONS, "unreviewed history")
    for rev in REVISIONS:
        source = work / rev
        run(cmd + ["--restore", history, "--revision", rev, "--out", source], work, None)
        for path, sha in (("Cargo.toml", MANIFEST), ("Cargo.lock", LOCK)):
            require(digest((source / path).read_bytes()) == sha, f"unexpected {path}")
        for item in ("build.rs", ".cargo", ".baifai-strain.json", "rust-toolchain", "rust-toolchain.toml"):
            require(not (source / item).exists(), f"unexpected build input {item}")


def build(source, work, env):
    # Share only dependency products. Force both package targets to be freshly compiled.
    executable = work / "target" / "release" / "baifai"
    run(["cargo", "clean", "--locked", "--offline", "--release", "-p", "baifai"], source, env)
    require(not executable.exists(), "stale host executable")
    artifacts = [json.loads(line) for line in run(BUILD, source, env).splitlines()]
    own = [a for a in artifacts if a.get("reason") == "compiler-artifact"
           and Path(a["manifest_path"]) == source / "Cargo.toml"]
    require(len(own) == 2 and all(a["fresh"] is False for a in own)
            and any(a.get("executable") == str(executable) for a in own),
            "cargo did not rebuild both host targets from this source")
    return executable


def compare(source, exe, env, current, references, row):
    cases = ["core", "io", "holes", "raytracer"]
    if source.name != REVISIONS[0]:
        cases.append("selfhost")
    if source.name in REVISIONS[7:]:
        cases.append("current")
    for case in cases:
        if case == "current":
            wire, ref = "compiler/compiler.bf2.json", current
            target = "companion output/current.bf"
        else:
            wire = f"examples/{case}.wire.json"
            target = f"examples/{case}.bf"
            ref = (source / target).read_bytes()
        output = source / f"compared-{case}.bf"
        inputs = dict(source=wire, source_sha256=digest((source / wire).read_bytes()),
                      reference=target, reference_sha256=digest(ref), size=len(ref))
        require(references.setdefault(case, inputs) == inputs, "reference changed across snapshots")
        cmd = [exe, "assemble", wire, output, "--no-cache"]
        if case == "holes":
            cmd.append("--allow-partial")
        run(cmd, source, env, timeout=90)
        got = output.read_bytes()
        if got != ref:
            row["mismatch"] = dict(case=case, actual_sha256=digest(got), size=len(got))
            raise ValueError("different output bytes for " + case)
        row["matched"].append(case)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--history", type=Path, default=ROOT / "output" / "history-latest")
    p.add_argument("--current", type=Path, default=ROOT / "output" / "current.bf")
    p.add_argument("--out", type=Path, required=True, help="new JSON report")
    args = p.parse_args()
    require(not args.out.exists(), "output file already exists")
    current = args.current.read_bytes()
    require(digest(current) == CURRENT, "unexpected companion reference")
    with tempfile.TemporaryDirectory(prefix="baifaiprover-revisions-") as tmp:
        work = Path(tmp).resolve()
        for parent in work.parents:
            for path in (".cargo/config", ".cargo/config.toml"):
                require(not (parent / path).exists(), "unexpected Cargo configuration in temporary path")
        restore(work, args.history.resolve())
        env = private_env(work, (work / REVISIONS[0] / "Cargo.lock").read_text())
        report = dict(format="baifaiprover-revisions-v1", command=BUILD,
                      rustc=run(["rustc", "-vV"], work, env).strip(),
                      cargo=run(["cargo", "--version"], work, env).strip(),
                      lock_sha256=LOCK, references={}, revisions=[],
                      scope="Host assembly and direct byte equality for these inputs only.",
                      gaps=["No guest instruction transcripts or semantic proofs are inferred.",
                            "The first commit has no self-hosting source.",
                            "The eighth and ninth commits contain compiler/compiler.bf2.json.",
                            "The current binary reference comes from the companion project."])
        for rev in REVISIONS:
            print(f"Building {rev[:12]}", file=sys.stderr, flush=True)
            row = dict(commit=rev, built=False, matched=[])
            report["revisions"].append(row)
            try:
                exe = build(work / rev, work, env)
                row["built"] = True
                compare(work / rev, exe, env, current, report["references"], row)
                print("Matched " + ", ".join(row["matched"]), file=sys.stderr, flush=True)
            except (ValueError, OSError, subprocess.TimeoutExpired) as e:
                row["error"] = str(e).replace(str(work), "<temporary>")
                print(row["error"], file=sys.stderr, flush=True)
        report["builds"] = sum(r["built"] for r in report["revisions"])
        report["matches"] = sum(len(r["matched"]) for r in report["revisions"])
        with args.out.open("x", encoding="utf-8") as out:
            json.dump(report, out, indent=2)
            out.write("\n")
        require(report["builds"] == len(REVISIONS) and report["matches"] == 46, "incomplete comparisons")


if __name__ == "__main__":
    try:
        main()
    except (ValueError, OSError, subprocess.TimeoutExpired) as exc:
        sys.exit(f"revisions: {exc}")
