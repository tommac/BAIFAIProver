#!/usr/bin/env python3
"""Print the exact Git objects for a pinned BAIFAI development history."""

import argparse
from collections import Counter
from itertools import islice
import json
from pathlib import Path
import textwrap

import history

TIP = "2184a5460c33cbfae1d86293f8a9c310427fb6c0"
LINE = 44
ROWS = 52
PAGE = LINE * ROWS
VOLUME = 200
RULES = Path(__file__).resolve().with_name("history_paper.md")


def require(ok, why):
    if not ok:
        raise ValueError(why)


def collect(root, tip):
    """Read only the commit graph reachable from the externally pinned tip."""
    ledger = history.offline(root, tip, None)
    require(ledger["object_format"] == "sha1", "this paper edition covers SHA-1 Git repositories")
    objects, snapshots = {}, []

    def get(kind, oid):
        if oid not in objects:
            data = (root / "objects" / oid).read_bytes()
            objects[oid] = (kind, history.checked_object(kind, oid, data))
        require(objects[oid][0] == kind, "unexpected Git object kind")
        return objects[oid][1]

    def walk(tree, prefix=""):
        for mode, name, key in history.tree_entries(get("tree", tree), 20):
            if mode == "40000":
                yield from walk(key, prefix + name + "/")
            else:
                get("blob", key)
                yield mode, prefix + name, key

    for item in ledger["commits"]:
        key = item["commit"]
        tree, parents, _ = history.commit_info(get("commit", key))
        files = sorted(walk(tree), key=lambda f: f[1])
        require(len(files) == item["files"], "file count mismatch")
        snapshots.append((key, tree, parents, files))
    require(len(objects) == ledger["coverage"]["objects"], "incomplete object set")
    return objects, snapshots


def page(header, lines):
    body = [header, "", *lines]
    require(len(body) <= ROWS + 2 and all(len(s) <= 108 for s in body), "page overflow")
    return ("\n".join(body) + "\n").encode("ascii")


def section(title, lines):
    chunks = iter(lines)
    pages = []
    while True:
        group = list(islice(chunks, ROWS))
        if not group:
            return b"\f".join(pages)
        pages.append(page(f"BAIFAIProver    {title}    page {len(pages) + 1}", group))


def edition(objects, snapshots):
    keys = sorted(objects)
    label = {oid: f"O{i:04d}" for i, oid in enumerate(keys, 1)}
    inventory = ["Object  Kind           Bytes   Pages          Git ID"]
    count = 0
    for oid in keys:
        kind, raw = objects[oid]
        first = count + 1
        count += max(1, (len(raw) + PAGE - 1) // PAGE)
        inventory.append(f"{label[oid]}   {kind:6}  {len(raw):12}   {first:04d}-{count:04d}      {oid}")
    commits = ["Commit  Root   Files   Commit ID                                 Parent objects"]
    paths = []
    for key, tree, parents, files in snapshots:
        base = " ".join(label[p] for p in parents) or "root"
        commits.append(f"{label[key]}   {label[tree]}  {len(files):4d}   {key}  {base}")
        paths.extend(["", f"{label[key]}   {key}   root {label[tree]}   {len(files)} tracked paths"])
        for mode, name, oid in files:
            paths.append(f"{label[key]}   {label[oid]}   {mode}   {json.dumps(name)}")

    counts = Counter(kind for kind, _ in objects.values())
    size = sum(len(data) for _, data in objects.values())
    rules = []
    for line in RULES.read_text(encoding="ascii").splitlines():
        rules.extend(textwrap.wrap(line, 106, break_on_hyphens=False) or [""])
    yield "01-rules.txt", section("Hand audit", rules)
    yield "02-inventory.txt", section("Object inventory", inventory)
    yield "03-paths.txt", section("Commit / blob / mode / path", paths)
    volumes = (count + VOLUME - 1) // VOLUME
    contents = [
        "BAIFAIProver    /    Git object supplement    /    1", "",
        "Expected tip " + snapshots[-1][0],
        f"{counts['commit']} commits, {counts['tree']} trees, {counts['blob']} blobs. "
        f"{len(keys)} objects, {size} raw bytes.",
        f"{count} octet pages in {volumes} volumes. Each volume holds up to {VOLUME} pages.",
        "Print monospaced, at least 108 columns by 54 lines. Form feed separates pages.",
        "Read 01-rules.txt, 02-inventory.txt and 03-paths.txt before the 04-octets volumes.",
        "All commit, tree and blob bytes are included once. No build or correctness claims follow.", "",
        *commits, "",
    ]
    for v in range(1, volumes + 1):
        contents.append(f"04-octets-{v:03d}.txt    pages {(v - 1) * VOLUME + 1:04d}-{min(v * VOLUME, count):04d}")
    yield "00-contents.txt", section("Contents", contents)

    pages, number = [], 0
    for oid in keys:
        kind, raw = objects[oid]
        for start in range(0, max(1, len(raw)), PAGE):
            number += 1
            volume = (number - 1) // VOLUME + 1
            header = (f"V{volume:03d}   page {number:04d}   {label[oid]}   {kind}   "
                      f"{len(raw)} bytes   {oid}")
            part = raw[start:start + PAGE]
            rows = [f"{start + i:08d} {part[i:i + LINE].hex(' ', -4)}"
                    for i in range(0, len(part), LINE)]
            pages.append(page(header, rows))
            if len(pages) == VOLUME or number == count:
                yield f"04-octets-{volume:03d}.txt", b"\f".join(pages)
                pages.clear()


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("archive", type=Path)
    p.add_argument("--tip", default=TIP, help="independently expected full Git SHA-1")
    group = p.add_mutually_exclusive_group(required=True)
    group.add_argument("--out", type=Path, help="new directory for printable ASCII volumes")
    group.add_argument("--check", type=Path, help="compare the entire paper edition to the archive")
    args = p.parse_args()
    require(history.valid_id(args.tip) and len(args.tip) == 40, "full SHA-1 tip required")
    root = args.archive.resolve()
    objects, snapshots = collect(root, args.tip)
    dest = args.out or args.check
    require(not dest.is_symlink(), "unsafe destination")
    history.outside(dest.resolve(), root)
    if args.out:
        dest.mkdir(parents=True, exist_ok=False)
    files, pages = set(), 0
    for name, data in edition(objects, snapshots):
        files.add(name)
        pages += data.count(b"\f") + 1
        path = dest / name
        if args.out:
            history.write_new(path, data)
        else:
            require(path.is_file() and not path.is_symlink() and path.read_bytes() == data,
                    "missing or changed paper file " + name)
    require({p.name for p in dest.iterdir()} == files, "unexpected paper files")
    verb = "Checked" if args.check else "Wrote"
    print(f"{verb} {pages} pages covering {len(objects)} objects at {args.tip}")


if __name__ == "__main__":
    try:
        main()
    except (ValueError, OSError) as exc:
        raise SystemExit(f"history paper: {exc}")
