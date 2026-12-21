#!/usr/bin/env python3
"""Independent, seed-specific pencil audit of an uncompressed bin.uleb128 run."""

import argparse
from hashlib import sha256
import json
from pathlib import Path
from itertools import zip_longest

SEED = "be62f1b7813237eea17bd6c919c455e08908b1d27550ae9c3607e8a5056f240b"
LISTING = "214627e389efaa6166be9327346ce1243b43bd906a7c68d6b5b0ba2d5cc3e9e1"
ULEB = "82ee97e6aea86358509d90c1b2cf925f82d8c78eeed009a01821cd5208636c4a"
U8 = "490121cf9c89521841a94fc8f50c11fed517296459673909611d7dadd5ae4de3"
DEFAULT_SEED = Path(__file__).resolve().parent.parent / "fixtures" / "seed.bf"

# Absolute decimal byte addresses in the seed. The complete two nodes, including
# their headers and unreachable branches, are transcribed for direct comparison.
LAYOUT = {
    71: "00 02 12 01 01 10 02 01 01 11 02 00 04 04 03",  # T1 i64, T7 bytes
    9305: "06" + b"bin.u8".hex() + "0b" + b"bin.uleb128".hex(),
    12879: "00",  # X0
    12950: "80 02",  # X4 length
    164531: "99 02" + U8 + "9a 02" + ULEB,  # aliases
    60216: U8 + "40000000 00 01 01 07 00 00 00 00 00 01 03",
    60263: "00 00 04",
    60266: "00 02 04",
    60269: "01 19 04 00 03 ff 01",
    60276: "02 16 07 01 03 01",
    60282: "03 45 07 00 07 01 07 02",
    60290: "03 07 03 02 01 00 02 00",
    60298: "01 00 00 01 04 02 00 00 07 04",
    60308: "01 07 00 00",
    60312: "00 06 00 00",
    118354: ULEB + "ca000000 00 01 01 07 00 00 00 00 00 01 04",
    118401: "00 00 02",
    118404: "00 19 04 00 03 ff ff ff ff 0f",
    118414: "01 02 00",
    118417: "01 01 03 07 00 07 01 03 06",
    118426: "03 01 07 01 05 07 04 06",
    118434: "02 03 06 00",
    118438: "03 03 06 01",
    118442: "04 03 06 02",
    118446: "05 19 07 02 03 ff 00",
    118453: "06 1e 07 02 03 07",
    118459: "07 21 07 06 03 00",
    118465: "02 07 07 02 00 03 00",
    118472: "00 00 04",
    118475: "08 1a 07 05 03 80 01",
    118482: "09 60 00" + U8 + "01 07 08",
    118520: "0a 43 07 03 07 09",
    118526: "0b 17 07 04 03 01",
    118532: "01 01 03 07 06 07 0a 07 0b",
    118541: "00 00 02",
    118544: "0c 60 00" + U8 + "01 07 05",
    118582: "0d 43 07 03 07 0c",
    118588: "00 07 0d 00",
}


def require(condition, message):
    if not condition:
        raise ValueError(message)


def digest(data):
    return sha256(data).hexdigest()


def seed_table(seed):
    for pc, text in LAYOUT.items():
        expected = bytes.fromhex(text)
        require(seed[pc:pc + len(expected)] == expected, f"wrong seed bytes at {pc}")
    table = seed[12952:13208]
    require(table == bytes(range(256)), "wrong byte table at 12952")
    require(digest(seed) == SEED, "wrong seed version")
    return table


def encode(number):
    """Direct mathematical reference for any integer, using its low 32 bits."""
    x = number % (2 ** 32)
    k = max(1, (x.bit_length() + 6) // 7)
    return bytes((x // 128 ** i) % 128 + 128 * (i + 1 < k) for i in range(k))


def expand(number, table):
    """Expand the two transcribed functions into rows without reading the log."""
    require(-(2 ** 63) <= number < 2 ** 63, "pilot input must fit signed i64")
    rows = []

    def line(text):
        rows.append(f"{len(rows) + 1} {text}\n")

    def value(size):
        return f"X{size}@{len(rows) + 1}"

    x = number & 0xffffffff
    prefix, origin, rank = b"", "X0@4", 6
    line(f"ENTER 118354 D0 {number}")
    line("REGION body")
    line(f"F 118404 and_bits {number} 4294967295 -> %0={x}")
    line("F 118414 const_bytes -> %1=X0@4")
    line(f"F 118417 jmp () -> B1 {x} {origin} 6")
    while True:
        q, digit = divmod(x, 128)
        line(f"F 118434 copy {x} -> %2={x}")
        copied = value(len(prefix))
        line(f"F 118438 copy {origin} -> %3={copied}")
        line(f"F 118442 copy {rank} -> %4={rank}")
        line(f"F 118446 and_bits {x} 127 -> %5={digit}")
        line(f"F 118453 ushr {x} 7 -> %6={q}")
        flag = "true" if q else "false"
        line(f"F 118459 ne {q} 0 -> %7={flag}")
        prior = f"true previous=Some({rank + 1})" if prefix else "false previous=None"
        line(f"RANK 118426 {rank} back={prior}")
        line(f"F 118465 br {flag} -> B{2 if q else 3}")
        if q:
            code = digit + 128
            line(f"F 118475 or_bits {digit} 128 -> %8={code}")
            call, reg, join = 118482, 9, 118520
        else:
            code = digit
            call, reg, join = 118544, 12, 118582

        line(f"F {call} call {code}")
        line(f"ENTER 60216 D1 {code}")
        line("REGION body")
        tab = value(256)
        line(f"F 60266 const_bytes -> %0={tab}")
        line(f"F 60269 and_bits {code} 255 -> %1={code}")
        line(f"F 60276 wadd {code} 1 -> %2={code + 1}")
        tag, byte = f"tag1@{len(rows) + 1}", value(1)
        line(f"F 60282 bytes_slice {tab} {code} {code + 1} -> %3={tag}")
        line(f"F 60290 match {tag} -> B2 {byte}")
        line(f"F 60312 ret {byte}")
        line(f"LEAVE 60216 D1 {byte}")
        line(f"BIND {call} %{reg}={byte}")

        prefix += table[code:code + 1]
        origin = value(len(prefix))
        line(f"F {join} bytes_concat {copied} {byte} -> %{reg + 1}={origin}")
        if not q:
            break
        line(f"F 118526 wsub {rank} 1 -> %11={rank - 1}")
        rank -= 1
        x = q
        line(f"F 118532 jmp () -> B1 {x} {origin} {rank}")

    line(f"F 118588 ret {origin}")
    line(f"LEAVE 118354 D0 {origin}")
    steps = 18 * len(prefix) + 1
    require(prefix == encode(number), "byte expansion disagrees with positional formula")
    require(sum(row.split()[1] == "F" for row in rows) == steps, "step count mismatch")
    line(f"HALT returned {origin} F={steps} C=0")
    return "".join(rows).encode("ascii"), prefix, origin, steps


def compare_rows(actual, expected):
    for i, (a, b) in enumerate(zip_longest(actual.splitlines(True), expected.splitlines(True)), 1):
        require(a == b, f"trace row {i} mismatch, expected {b!r}")


def audit(root, number, seed_path):
    seed = seed_path.read_bytes()
    table = seed_table(seed)
    expected, output, origin, steps = expand(number, table)

    def read(name):
        path = root / name
        require(path.is_file() and not path.is_symlink(), f"missing or unsafe {name}")
        return path.read_bytes()

    require(read("compiler.bf") == seed, "compiler.bf differs from pinned seed")
    require(digest(read("listing.txt")) == LISTING, "listing.txt differs from seed listing")
    require(not (root / "output.bf").exists(), "unexpected output.bf")
    arg = f"[{number}]".encode()
    require(read("input") == arg, "input mismatch")
    config = dict(version=1, entry="bin.uleb128", input=digest(arg), compiler=SEED,
                  max_steps=500_000_000, max_depth=4096, compress=False)
    raw = json.dumps(config, indent=2).encode()
    require(read("run.json") == raw, "run.json differs from the default pilot profile")
    trace = root / "trace"
    require(not trace.is_symlink() and [p.name for p in trace.iterdir()] == ["000001.txt"],
            "expected exactly one uncompressed trace volume")
    compare_rows(read("trace/000001.txt"), expected)
    require(read("output.bin") == output, "output.bin mismatch")
    receipt = dict(claim="execution only; no general compiler or safety proof",
                   config_sha256=digest(raw), contract_steps=0, output_bytes=len(output),
                   output_sha256=digest(output), rows=expected.count(b"\n"),
                   status="returned", steps=steps, value=origin, volumes=1)
    require(read("result.json") == json.dumps(receipt, indent=2, sort_keys=True).encode(),
            "result.json mismatch")
    return f"bin.uleb128({number}) = {output.hex(' ')}, {steps} steps, {receipt['rows']} rows checked"


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("pilot", type=Path)
    parser.add_argument("--input", type=int, default=300, help="expected signed i64 argument")
    parser.add_argument("--seed", type=Path, default=DEFAULT_SEED)
    args = parser.parse_args()
    try:
        print(audit(args.pilot, args.input, args.seed))
    except (OSError, ValueError) as exc:
        parser.exit(1, f"manual: {exc}\n")
