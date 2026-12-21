# A proof for guarded signed division

At BAIFAI revision `92054d7585a73d4b097bd2fd422bffffcf3c63d6` the compact
example `fn safe_div (i i i) -> i = (sdiv_or $0 $1 $2)` takes a dividend a,
divisor b and fallback f. Let M = 2⁶³. Each input lies in [−M, M−1].

**Claim.** For every input triple, the ten-block fragment below reaches its
continuation in three to six block visits without an arithmetic trap.
It delivers f when b = 0 or when a = −M and b = −1. In every other case
it delivers the mathematical quotient truncated toward zero. Converting
this integer back to a signed 64-bit word preserves its value.

## Compare the lowering

In src/compact.rs lines 3255–3261 the compiler lowers all three expressions
before calling `emit_safe_div_mod` with `is_mod = false`. Lines 4858–4979
give the fragment below. Number the existing entry locally as B0, then
number the nine new blocks in allocation order. For the division and
subtraction traps compare src/vm.rs lines 828–840 and 866–886.

| Block | Action | Successor |
| --- | --- | --- |
| B0 | Test b > 0 | B1 if true, B2 otherwise |
| B1 | Checked a divided by b | B9 with the quotient |
| B2 | Test b < −1 | B3 if true, B4 otherwise |
| B3 | Checked a divided by b | B9 with the quotient |
| B4 | Test b = 0 | B5 if true, B6 otherwise |
| B5 | Forward f | B9 with f |
| B6 | Test a > −M | B7 if true, B8 otherwise |
| B7 | Checked subtraction 0 − a | B9 with the difference |
| B8 | Forward f | B9 with f |
| B9 | Copy block parameter 0 | Deliver the copied value |

For a nonzero divisor, truncate by dividing the absolute values, taking
the integer floor and applying the quotient's sign. The Lean definition
uses `Int.tdiv`. Both arithmetic operations trap if their mathematical
result falls outside [−M, M−1]. Division also traps for a zero divisor.
The actual B7 opcode is subtraction.

## Check every path by hand

1. For b = 1 the quotient equals a. For |b| ≥ 2, its absolute value is
   floor(|a| / |b|) ≤ M/2, which fits even when a = −M.
   This covers all divisions reached in B1 and B3.
2. The only integers left after B0 and B2 both test false are 0 and −1.
   Zero reaches B5, which performs no division. Otherwise b = −1.
3. At B6, if a > −M then −M+1 ≤ a ≤ M−1. Negating both bounds shows
   −M+1 ≤ 0−a ≤ M−1. This equals division by −1 exactly. If the test
   fails then a = −M. Its negation would be M, outside the signed range,
   so B8 forwards f without computing it.
4. B9 copies exactly the argument sent by the selected predecessor.
   The complete path list gives the terminal bound. Each row counts B9.

| Condition | Visited blocks | Count | Output |
| --- | --- | ---: | --- |
| b > 0 | 0, 1, 9 | 3 | Truncated quotient |
| b < −1 | 0, 2, 3, 9 | 4 | Truncated quotient |
| b = 0 | 0, 2, 4, 5, 9 | 5 | f |
| b = −1 and a > −M | 0, 2, 4, 6, 7, 9 | 6 | −a |
| b = −1 and a = −M | 0, 2, 4, 6, 8, 9 | 6 | f |

For example, −7 divided by 3 produces −2, and 7 divided by −3 produces
−2. The inputs (−M, −1, −2) take the last path and deliver −2. Forcing
that input into B7 would overflow. These cases distinguish truncation
from rounding down and test whether the exceptional operation is skipped.

## Lean correspondence and limits

For a byte check, read the isolated wire declaration in the appendix.
Apply W01 through W08. Compare its node at [92,284) to [3927,4119)
in the archived examples/total_showcase.bf. Both use type index 0 for
i64. The 32-byte identifier, four-byte length and 156 body bytes agree.
There are no external calls or constant-pool references in this node.
The proof command checks this equality outside Lean. Check the block
table against the instructions separately.

`BAIFAIProver.SafeDiv.div_fits` and `div_ok` prove step 1.
`minus_one` proves the B7 arithmetic in step 3. `exceptional` checks
the traps for unguarded zero division, −M divided by −1 and 0−(−M).
`exact_result` follows the branches for all inputs, and `visits_bound`
counts the visits. `correct_i64` quantifies directly over three signed
64-bit words, without input assumptions. It establishes exact execution
to the terminal return and lossless conversion of the result.

The statement concerns the manually transcribed fragment on values already
computed. It does not prove correctness of the parser, evaluation of the
three argument expressions, emission of the graph by the Rust implementation,
VM dispatch, or the surrounding function. A fallible fallback expression can
fail before this fragment begins. The visit count measures this fragment's
blocks only. It gives no VM instruction or host resource guarantee.
