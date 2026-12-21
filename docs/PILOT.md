# Pencil audit of `bin.uleb128(300)`

**Expected result · `ac 02` · 37 VM steps · 51 journal rows.** The claim covers one call in the archived seed. You can check it on paper with the numbered trace and a hex printout of the seed. The steps below use absolute decimal byte offsets, starting at zero. Byte values are hexadecimal.

Start with the [four printed pages](../evidence/Compiler-calculation.pdf) or the [numbered trace](../formal/BAIFAIProver/pilot-300.txt) and [archived program](../fixtures/seed.bf). For the optional software comparison, generate `output/pilot` using the [quick start](../README.md#try-it-from-a-fresh-clone).

## Identify the code

1. The input file contains `[300]`. Find the length-prefixed strings `bin.u8` at 9305 and `bin.uleb128` at 9312. Their string indexes are 281 and 282. At 164531 and 164565 the alias entries begin with `99 02` and `9a 02` respectively. For example, `1a` plus twice 128 gives 282. Match each following 32-byte identifier against the function table.
2. The helper starts at 60216 and the encoder at 118354. Each record starts with its identifier and a four-byte little-endian body length. The lengths are 64 and 202. Both functions take one signed integer, return bytes and have only a body region. The two calls at 118482 and 118544 each contain the helper's identifier beginning three bytes after the call offset.
3. For an instruction read destination, opcode and operands in order. Operand tags `03`, `04`, `06`, `07` mean signed literal, argument, block slot and register. At 118446, `05 19 07 02 03 ff 00` puts register 2 AND 127 in register 5. At 118465, `02 07 07 02 00 03 00` branches on register 7 to block 2 for true or block 3 for false. The complete two records are transcribed as hex in `tools/manual.py` under `LAYOUT`.
4. Empty bytes are pool entry X0 at 12879. X4 starts at 12950 with length `80 02`, meaning 256. Check that offsets 12952 through 13207 contain `00` through `ff` in order. In the trace, `Xn@r` denotes n bytes from row r. Each copy gets a new row reference.

## Work the trace

| Rows | Offsets | Check |
| --- | --- | --- |
| 1–5 | 118404, 118414, 118417 | Mask 300 to 32 bits. Jump to B1 with 300, empty bytes and rank 6. |
| 6–13 | 118434, 118438, 118442, 118446, 118453, 118459, 118465 | Copy the three slots. Since 300 = 2 × 128 + 44, the remainder is 44 and the quotient is 2. Record rank 6 at header 118426. Take B2. |
| 14–25 | 118475, 118482 | Set the continuation bit. The helper receives 44 + 128 = 172 and returns `ac` from offset 13124. |
| 26–28 | 118520, 118526, 118532 | Append `ac`, subtract 1 from the rank and jump to B1 with 2, `ac` and 5. |
| 29–36 | Same B1 offsets | Now 2 = 0 × 128 + 2. Check 0 ≤ 5 < 6 on the back edge. Take B3. |
| 37–47 | 118544 | The helper receives 2 and returns `02` from offset 12954. |
| 48–51 | 118582, 118588 | Append, return and halt with `X2@48`. The output file must contain exactly `ac 02`. |

**Helper, rows 16–24 and 38–46.** At 60266 load X4. At 60269 mask the argument with 255 to obtain j. At 60276 compute j + 1. At 60282 select the half-open slice [j, j + 1). It always exists since 0 ≤ j ≤ 255. Match the successful variant at 60290 and return its single byte at 60312. The two slice origins are rows 21 and 43.

## Check the count and result

Only rows marked F cost function steps. There are three entry steps, two seven-step B1 passes, one five-step B2, one three-step B3 and two six-step helper bodies. The sum is 37. Ranks, frame changes, bindings and the halt account for the other 14 rows. There are no contract steps.

For a signed input x let u be its residue modulo 2³². After k continuations the remaining value is ⌊u / 128ᵏ⌋, the rank is 6 − k and the prefix holds the first k base-128 digits, least significant first, each with bit 7 set. Division by 128 preserves this statement. The last digit has no continuation bit. Since 128⁵ > 2³², at most five bytes are needed, so at most four back edges occur. For n bytes the cost is 3 + 7n + 5(n − 1) + 3 + 6n = 18n + 1. For 300, decoding gives (172 − 128) + 128 × 2 = 300.

## Optional automatic comparison

Run `python3 tools/manual.py output/pilot` from the project root and `python3 tests/test_manual.py` for the mutation and boundary tests. The script independently expands both functions and checks every row, program bytes, input, output and receipt. It pins the seed and companion listing, and expects default limits and an uncompressed trace. Use `--input N` for another signed 64-bit run of this entry point. These checks cover this seed and helper, with no inference about other compiler functions.
