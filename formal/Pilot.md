# Checking the 37 steps for 300

This is a closed execution proof for two routines in the BAIFAI seed at
commit `92054d7585a73d4b097bd2fd422bffffcf3c63d6`. The input is 300.
The transcript contains 37 functional instructions and terminators plus
14 bookkeeping events. All byte addresses below are decimal, zero-based.

## Tie the instructions to the two records

Use the archived seed in the 06 appendix for this example. Its addresses
are specific to that binary. Compare `rawU8` and `rawUleb` against the seed at
[60216,60316) and [118354,118592). The first 32 bytes are the node name.
The four little-endian bytes after it give body lengths 64 and 202. Thus
both end positions are start + 36 + length. In each record the next 11
bytes specify the common function metadata and the block count. The
last zero is the absent mocks field. The body of each block begins with
its parameter count, type indices, flags and any ranking operand, followed
by the instruction count. The terminator follows the counted instructions.

| Function and block | First instruction | Instructions before terminator | Terminator address |
| --- | ---: | ---: | ---: |
| u8 B0 | 60266 | 4 | 60290 |
| u8 B1 | 60302 | 1 | 60305 |
| u8 B2 | 60312 | 0 | 60312 |
| uleb128 B0 | 118404 | 2 | 118417 |
| uleb128 B1 | 118434 | 6 | 118465 |
| uleb128 B2 | 118475 | 4 | 118532 |
| uleb128 B3 | 118544 | 2 | 118588 |

The function `fetch` lists the instructions at those addresses.
`argBytes` and `opBytes` give their encodings. Operand tags 3, 4, 6 and 7
are a signed literal, function parameter, block slot and register.
For example the bytes 05 19 07 02 03 ff 00 at 118446 put the bitwise
AND of register 2 and the signed literal 127 into register 5. The extra
00 is required because bit 6 of 7f would mean a negative final digit.
The two direct calls contain the complete 32-byte u8 identifier.
`spanBytes` locates each next instruction by adding the preceding
encoding length. Theorems `exact_u8`, `exact_uleb` and `addresses` check
the entire reconstructed records and all block start positions, including
the unvisited failure branch. These are encodings of the restricted
listing. They do not establish uniqueness of a general binary decoder.

Check the external data separately. The empty blob at 12879 has length
zero. The blob at 12950 starts with 80 02, meaning 256 bytes. Its data
at [12952,13208) must run from 00 to ff in order. Compare this with
`ULEB.table`. The two alias bindings begin at 164531. The relevant
string pool entries at 9305 name bin.u8 and bin.uleb128. The model
assumes those bindings, the table and the type indices have been checked.

## Replay the printed rows

Each `Row.store` is an F row with a destination. `Row.jump`, `Row.call`
and `Row.ret` are also F rows. The list position counts from one.
Each byte value records the origin row and its complete contents.
For example X1@21 means the one byte ac obtained at row 21.
A copy assigns a new origin. Passing a block parameter, calling or
returning preserves the supplied byte value until it is copied.
Within each frame read the latest write to a register. Evaluate all
outgoing slots before replacing the old vector. Calls save the caller
and its next instruction address. Returns restore it and bind the result.

| Rows | Check | F count |
| --- | --- | ---: |
| 1–5 | Enter uleb128. Mask 300 to its low 32 bits and pass (300, empty, 6) to B1. | 3 |
| 6–13 | Copy the slots. 300 AND 127 is 44. Shift by 7 gives 2, so branch B2. Record initial rank 6. | 7 |
| 14–17 | Set bit 7 of 44, giving 172, then enter u8 at depth 1. | 2 |
| 18–25 | Slice table indices [172,173). Match tag 1, return ac and bind register 9. | 6 |
| 26–28 | Append ac, subtract one and pass (2, ac, 5) to B1. | 3 |
| 29–36 | The new digit is 2. The shift gives zero. Verify 5 < 6 and branch B3. | 7 |
| 37–39 | Enter u8 with 2. | 1 |
| 40–47 | Slice [2,3), match, return 02 and bind register 12. | 6 |
| 48–51 | Append 02 to ac, return ac 02, leave and halt. | 2 |

The sum is 37. No contract region was entered. The independent check
(172−128) + 128·2 = 300 reconstructs the input.

## Exact proof boundary

`BAIFAIProver.Pilot.exact_rows` checks equality of the generated and
transcribed typed events, including all operands, destination values,
branch parameters, origins, call bindings and both ranks. `counts` checks
51 total rows and 37 functional rows. `short_fuel` establishes that 36
functional steps cannot finish. `output300` reads the actual last row.
`model_agrees` equates the output to the loop model at 300, and
`decoded300` proves that reading these bytes followed by any suffix
returns 300 and leaves the suffix untouched.

`BAIFAIProver.Bridge.exact_utf8` also maps each event to its text fields,
numbers the lines starting at one and puts LF after every line, including
the last. The kernel checks the result against all 1,572 bytes of the
embedded pilot transcript. The proof command separately compares a fresh
recording with this file and independently recalculates the rows in Python.

The proof uses a small instruction interpreter specialized to this path.
It assumes nonnegative operands, one level of calls, a single loop header
whose only reentry is the back edge, fixed branch targets and no contract
regions. The full seed, general loader, text parser, Rust VM, other inputs
and historical execution remain outside these theorems. The literal arrays
and typed expected rows must be compared with the actual seed and paper
record. The computation runs inside Lean's kernel and requires no external
evaluator. The tables above describe a separate paper check.
