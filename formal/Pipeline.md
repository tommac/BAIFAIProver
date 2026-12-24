# The four compiler passes

The archived and maintained compilers both begin compilation at
`selfhost.compile_wire_to_bf`. This proof checks the entry function's
seven-block control flow. It treats calls as returning their specified
shapes. The internal behavior of each call is a separate obligation.

## Match the two entry functions

Use the 06-seed and 06-current byte tables for this appendix. Read decimal
offsets from zero and use the B, I and T rules. Start at 57073 in the seed
and at 87785 in the maintained compiler. Each record is 299 bytes long.
The first 32 bytes identify the entry, and 07 01 00 00 means a 263-byte
body. There is one argument of type 7 (bytes). The result type index is
61 in the seed and 66 in the maintained binary. Each names a sum with
string first and bytes second. Verify those pool entries separately.

| Item | Seed offset | Maintained offset |
| --- | ---: | ---: |
| Entry ID | 57073 | 87785 |
| wire.parse_document ID | 103448 | 122100 |
| hash.integrate_wire_doc ID | 70395 | 69568 |
| check.check_module ID | 123538 | 128172 |
| bf.encode_module ID | 24879 | 25493 |

At offsets 53, 120, 187 and 254 relative to each entry, match the 32-byte
call target to the ID in the corresponding row. Check the aliases in the
directory. Confirm the seven blocks below. The document slot type is
66 in the seed and 80 in the maintained compiler. The module slot type is
32 and the string slot type is 6. A match sends the selected payload to
slot 0 of its destination. Registers persist across jumps.

| Block | Instruction pattern and successor |
| --- | --- |
| B0 | Parse argument 0 to %0. Match %0 to B1 on error or B2 on success. |
| B1 | Inject slot 0 at tag 0 to %1. Return %1. |
| B2 | Copy slot 0 to %2. Integrate %2 to %3. Match %3 to B3 or B4. |
| B3 | Inject slot 0 at tag 0 to %4. Return %4. |
| B4 | Copy slot 0 to %5. Check %5 to %6. Match %6 to B5 or B6. |
| B5 | Inject slot 0 at tag 0 to %7. Return %7. |
| B6 | Copy slot 0 to %8. Encode %5 to %9. Inject %9 at tag 1 to %10. Return %10. |

## The latest edition

`fixtures/latest.bf2.json` is the compiler that BAIFAI's promotion gate runs
today. It adds the `fs.write` effect. Its entry record has the same seven
blocks and `exact_latest` checks all 299 bytes. The record starts at 44244.
The four passes start at 37399 (wire.parse_document), 59780
(hash.integrate_wire_doc), 93901 (check.check_module) and 27156
(bf.encode_module). The type pool moved, so the document slot type is 60 and
the module slot type is 33. Both name the same types as before.

The gate records and replays this compiler compiling itself on every run. The
archived records, printed books and Reader still cover the maintained edition
only.

## Proof by cases

If parsing returns a diagnostic, B1 returns it unchanged and no later
pass runs. Otherwise B2 receives the parsed document. Its error payload
goes unchanged through B3. Its success payload is the linked module at B4.
The checker's error travels through B5. On success B6 copies the checker's
message but sends register 5 to the encoder. Register 5 still holds the
module checked in B4. The returned bytes therefore come from that same
module. Every path uses at most four outer blocks, excluding the calls.

For any observation, assume successful parsing preserves it from the source
to the document, integration preserves it from the document to the module,
checking establishes validity, and encoding preserves it from a valid
module to the target. On a successful path the four premises apply to
the very same intermediate objects. Chaining the three equivalences proves
that the source and output admit exactly the same observation.

## Exact scope

Lean checks the serialized entry records with `exact_seed`,
`exact_current` and `exact_latest`. The same block list drives the specialized interpreter
in `order` and `success_iff`. The final theorem `preserves` is conditional
on the four premises above. It establishes the composition rule and leaves
each premise open for the actual passes. The model excludes nonreturning
calls, resource exhaustion and traps. The byte comparisons to the actual
compiler images are made externally. A full VM refinement theorem and
proofs of the compilers' individual pass bodies remain open.
