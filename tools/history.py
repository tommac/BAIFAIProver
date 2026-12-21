#!/usr/bin/env python3
"""Archive the Git ancestry of one compiler revision, or check and restore it offline."""

import argparse
import difflib
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
from contextlib import contextmanager
from functools import lru_cache
from unicodedata import normalize

FORMAT = "baifaiprover-history-v1"

# These are review prompts. A path match can never discharge an obligation.
OBLIGATIONS = {
    "input": "Parse the accepted source bytes and resolve names and types unambiguously.",
    "lowering": "Preserve results, contracts and failures when lowering compact syntax to SSA.",
    "identity": "Preserve bindings through linking, renaming and recursive component ordering.",
    "checking": "Establish type, control flow, effects, hole and ranking invariants.",
    "codec": "Preserve the module through exact binary encoding and decoding.",
    "execution": "Preserve values, failures and effect traces under the stated resource model.",
    "safety": "Justify each reported safety and termination claim with its assumptions.",
    "bootstrap": "Relate host and guest compilation, separating byte equality from correctness.",
    "extensions": "Reassess active extensions, patches and cached evidence.",
    "build": "Record the build inputs, driver configuration and dependency closure.",
    "spec": "Review the specification and identify affected formal statements.",
    "corpus": "Reassess fixtures and tests and their relationship to claimed coverage.",
    "scope": "Classify this unrecognized path manually before carrying any evidence forward.",
}

RUST = {
    "agent": "extensions checking", "binary": "codec", "cache": "extensions checking",
    "check": "checking", "compact": "input lowering", "compiler": "input checking codec",
    "crypto": "extensions", "diagnostic": "checking", "evolve": "extensions",
    "genes": "extensions input safety", "hash": "identity", "holes": "checking",
    "ir": "input lowering identity checking codec execution safety", "lib": "build",
    "main": "build input checking codec execution safety bootstrap",
    "selfhost": "bootstrap input checking codec execution", "serve": "extensions checking",
    "source": "input identity", "verify": "safety", "vm": "execution safety",
    "wire": "input identity",
}


def classify(path):
    if path.startswith("src/") and path.endswith(".rs") and path[4:-3] in RUST:
        return "host", RUST[path[4:-3]].split()
    if path.startswith("compiler/") or path.startswith("examples/selfhost."):
        return "guest", "bootstrap input identity checking codec execution".split()
    if path in ("Cargo.lock", "Cargo.toml", "Makefile", "build.rs") or path.startswith(".github/"):
        return "build", ["build"]
    if path.startswith(("genes/", "evolution/")):
        return "evolution", ["extensions"]
    if path.startswith(("tests/", "examples/")) or path == "verify_baifai_paper.py":
        return "evidence", ["corpus"]
    if path.startswith(("schemas/", "docs/")):
        return "specification", ["spec"]
    if path.startswith("paper/") or path in ("CITATION.cff", "README.md", "TLDR.md", ".gitignore"):
        return "documentation", []
    return "unclassified", ["scope"]


def require(test, reason):
    if not test:
        raise ValueError(reason)


def valid_id(oid):
    return re.fullmatch(r"[0-9a-f]{40}|[0-9a-f]{64}", oid) is not None


def outside(dest, source):
    require(dest != source and source not in dest.parents, f"output must be outside {source}")


@contextmanager
def repository(repo, revision, out):
    # No checkout, filters, hooks, replacement objects, network fetch or index refresh.
    env = {k: v for k, v in os.environ.items() if not k.startswith("GIT_")}
    env.update(GIT_ALLOW_PROTOCOL="", GIT_NO_LAZY_FETCH="1", GIT_OPTIONAL_LOCKS="0")
    git = ["git", "--no-replace-objects", "-C", str(repo)]

    def resolve(*args):
        return subprocess.check_output(git + ["rev-parse", *args], env=env).decode().strip()

    for arg in ("--show-toplevel", "--absolute-git-dir", "--git-common-dir"):
        outside(out, Path(resolve("--path-format=absolute", arg)).resolve())
    tip = resolve("--verify", "--end-of-options", revision + "^{commit}")
    require(valid_id(tip), "revision did not resolve to a single commit")

    with subprocess.Popen(git + ["cat-file", "--batch"], env=env,
                          stdin=subprocess.PIPE, stdout=subprocess.PIPE) as proc:
        def read(kind, oid):
            proc.stdin.write((oid + "\n").encode())
            proc.stdin.flush()
            parts = proc.stdout.readline().decode().split()
            require(len(parts) == 3 and parts[:2] == [oid, kind],
                    f"missing or invalid {kind} {oid}. Complete local ancestry is required")
            raw = proc.stdout.read(int(parts[2]))
            require(proc.stdout.read(1) == b"\n", "truncated object stream")
            return raw
        yield tip, read


def safe_name(name):
    # Refuse aliases on case-insensitive and normalizing filesystems as well.
    key = normalize("NFKC", name).casefold()
    require(key not in ("", ".", "..", ".git", "git~1") and not key.endswith((".", " "))
            and not any(c in "/\\:" or not c.isprintable() for c in key),
            f"unsupported path component {name!r}")
    return key


def tree_entries(raw, width):
    pos, names = 0, set()
    while pos < len(raw):
        end = raw.index(b"\0", pos)
        mode, name = raw[pos:end].decode("utf-8").split(" ", 1)
        key = safe_name(name)
        require(key not in names, f"duplicate path component {name!r}")
        names.add(key)
        require(mode in ("40000", "100644", "100755"),
                f"unsupported Git mode {mode} for {name!r}. Links are never extracted")
        pos = end + 1 + width
        require(pos <= len(raw), "truncated tree entry")
        yield mode, name, raw[end + 1:pos].hex()


def commit_info(raw):
    header, _, msg = raw.partition(b"\n\n")
    lines = header.split(b"\n")
    require(lines[0].startswith(b"tree "), "missing commit tree")
    tree = lines[0][5:].decode("ascii")
    parents = [line[7:].decode("ascii") for line in lines if line.startswith(b"parent ")]
    subject = msg.partition(b"\n")[0].decode("utf-8", "replace")
    return tree, parents, subject


def diff(parent, commit, old, new, read, emit):
    changes, lines = [], []
    filename = f"changes/{commit}-from-{parent or 'empty'}.diff"
    for path in sorted(set(old) | set(new)):
        before, after = old.get(path), new.get(path)
        if before == after:
            continue
        category, impact = classify(path)
        status = "add" if not before else "delete" if not after else "modify"
        changes.append(dict(path=path, change=status, category=category,
                            obligations=impact, before=before, after=after))
        lines.append(f"\n{status} {path} [{category}] {' '.join(impact)}\n")
        data = []
        for sign, entry in (("-", before), ("+", after)):
            if entry:
                lines.append(f"{sign} {entry['mode']} {entry['blob']}\n")
            data.append(read("blob", entry["blob"]) if entry else b"")
        if data[0] == data[1]:
            continue
        try:
            a, b = [d.decode("utf-8").splitlines() for d in data]
            if any(b"\0" in d for d in data) or any(len(s) > 4096 for seq in (a, b) for s in seq):
                raise ValueError
        except ValueError:
            lines.append("Binary or long lines. Read the exact objects above.\n")
        else:
            lines.extend(s + "\n" for s in difflib.unified_diff(
                a, b, "a/" + path, "b/" + path, lineterm=""))
    emit(filename, "".join(lines).encode())
    return dict(parent=parent, diff=filename, changes=changes)


def ledger(history):
    rows = ["# BAIFAI compiler history", "", f"Tip `{history['head']}`", "",
            f"Archived all {len(history['commits'])} reachable commits and their tracked files.",
            "Each comparison lists changes against one parent. Roots start from an empty tree.",
            "The archive records source history only. No historical builds or proofs were run.",
            "Review prompts come from paths. An empty list carries no correctness guarantee.",
            "", "## Review prompts", ""]
    rows.extend(f"- **{k}** — {v}" for k, v in OBLIGATIONS.items())
    for item in history["commits"]:
        subject = "".join(c if c.isalnum() or c in " .,:+-/" else "\\" + c
                          for c in item["subject"] if c.isprintable())
        rows.extend(["", f"## {item['commit'][:12]} {subject}", "",
                     f"Commit `{item['commit']}`  ", f"Tree `{item['tree']}`  ",
                     f"{item['files']} files. Replay unattempted. Proof coverage unassessed.", ""])
        for edge in item["comparisons"]:
            base = edge["parent"] or "empty tree"
            rows.append(f"- [Changes from {base}]({edge['diff']}) · {len(edge['changes'])} paths")
        rows.append("- Review " + (", ".join(item["obligations"]) or "documentation"))
    return ("\n".join(rows) + "\n").encode()


def checked_object(kind, oid, data):
    algo = "sha1" if len(oid) == 40 else "sha256"
    h = hashlib.new(algo, f"{kind} {len(data)}\0".encode())
    h.update(data)
    require(h.hexdigest() == oid, f"incorrect {kind} contents for {oid}")
    return data


def derive(tip, source, emit, archiving):
    require(valid_id(tip), "invalid archive tip")
    algo = "sha1" if len(tip) == 40 else "sha256"
    objects = set()

    @lru_cache(maxsize=256)
    def read(kind, oid):
        require(valid_id(oid) and len(oid) == len(tip), "invalid Git object ID")
        data = checked_object(kind, oid, source(kind, oid))
        if archiving and oid not in objects:
            emit("objects/" + oid, data)
        objects.add(oid)
        return data

    @lru_cache(maxsize=128)
    def snapshot(tree):
        files = {}
        for mode, name, oid in tree_entries(read("tree", tree), len(tip) // 2):
            if mode == "40000":
                files.update((name + "/" + p, v) for p, v in snapshot(oid).items())
            else:
                read("blob", oid)
                files[name] = dict(mode=mode, blob=oid)
        return files

    # Explicit DFS over raw parents also detects incomplete shallow histories.
    pending, trees, commits = [tip], {}, []
    while pending:
        oid = pending[-1]
        if oid in trees:
            pending.pop()
            continue
        tree, parents, subject = commit_info(read("commit", oid))
        missing = [p for p in parents if p not in trees]
        if missing:
            pending.extend(reversed(missing))
            continue
        pending.pop()
        files = snapshot(tree)
        comparisons = [diff(p, oid, snapshot(trees[p]) if p else {}, files, read, emit)
                       for p in parents or [None]]
        impact = sorted({o for e in comparisons for c in e["changes"] for o in c["obligations"]})
        commits.append(dict(commit=oid, tree=tree, parents=parents, subject=subject,
                            files=len(files), comparisons=comparisons, obligations=impact,
                            replay="not_run", proof_coverage="unassessed"))
        trees[oid] = tree

    coverage = dict(commits=len(commits), objects=len(objects),
                    parent_edges=sum(len(c["parents"]) for c in commits),
                    builds_replayed=0, proofs_checked=0,
                    gaps=["Only tracked files and reachable commits are included.",
                          "No build, replay, semantic equivalence or safety result is inferred.",
                          "Review prompts are path-based and may be incomplete."])
    history = dict(format=FORMAT, head=tip, object_format=algo, coverage=coverage,
                   obligations=OBLIGATIONS, commits=commits)
    emit("HISTORY.md", ledger(history))
    emit("history.json", (json.dumps(history, indent=2, sort_keys=True) + "\n").encode())
    return history, snapshot


def write_new(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("xb") as f:
        f.write(data)


def archive(repo, revision, out):
    with repository(repo, revision, out) as (tip, source):
        out.mkdir(parents=True, exist_ok=False)
        return derive(tip, source, lambda name, data: write_new(out / name, data), True)[0]


def offline(root, revision, out):
    def load(name):
        path = root / name
        require(path.resolve() == path and path.is_file(), f"missing or unsafe archive file {name}")
        return path.read_bytes()

    def compare(name, data):
        require(load(name) == data, f"archive mismatch in {name}")

    index = json.loads(load("history.json"))
    require(isinstance(index, dict) and index.get("format") == FORMAT
            and isinstance(index.get("head"), str), "invalid history manifest")
    tip = index["head"]
    if not out and revision != "HEAD":
        require(revision == tip, "expected tip must equal the full archived commit ID")
    history, snapshot = derive(tip, lambda _, oid: load("objects/" + oid), compare, False)
    if out:
        outside(out, root)
        prefix = tip if revision == "HEAD" else revision
        matches = [c for c in history["commits"] if c["commit"].startswith(prefix)]
        require(len(prefix) >= 7 and len(matches) == 1, "unknown or ambiguous archived commit")
        target = matches[0]
        files = snapshot(target["tree"])
        out.mkdir(parents=True, exist_ok=False)
        for name, entry in sorted(files.items()):
            path = out / name
            oid = entry["blob"]
            write_new(path, checked_object("blob", oid, load("objects/" + oid)))
            path.chmod(int(entry["mode"], 8) & 0o777)
        print(f"Restored {len(files)} files at {target['commit']}")
    return history


def main():
    p = argparse.ArgumentParser(description=__doc__)
    action = p.add_mutually_exclusive_group(required=True)
    action.add_argument("--repo", type=Path, help="read committed history from a local Git checkout")
    action.add_argument("--verify", type=Path, help="check a history directory offline")
    action.add_argument("--restore", type=Path, help="check and restore a snapshot offline")
    p.add_argument("--revision", default="HEAD", help="Git revision, expected tip or snapshot ID")
    p.add_argument("--out", type=Path, help="new directory for archive or restored sources")
    args = p.parse_args()
    if bool(args.out) == bool(args.verify):
        p.error("--repo and --restore require --out. Omit --out for --verify")
    try:
        out = args.out.resolve() if args.out else None
        if out:
            require(not args.out.is_symlink(), "output path must not be a symbolic link")
            for parent in out.parents:
                # Offline restoration has no --repo parameter. Protect the compiler checkout.
                if (parent / ".git").exists() and (parent / "Cargo.toml").is_file():
                    cargo = (parent / "Cargo.toml").read_text(encoding="utf-8")
                    require(not re.search(r'^name\s*=\s*["\']baifai["\']', cargo, re.M),
                            f"output must be outside {parent}")
        if args.repo:
            history = archive(args.repo.resolve(), args.revision, out)
        else:
            history = offline((args.verify or args.restore).resolve(), args.revision, out)
        verb = "Archived" if args.repo else "Checked"
        print(f"{verb} {len(history['commits'])} commits through {history['head']}. "
              "No compiler builds or semantic proofs were run.")
    except (ValueError, OSError, subprocess.CalledProcessError, RecursionError) as e:
        p.exit(1, f"history: {e}\n")


if __name__ == "__main__":
    main()
