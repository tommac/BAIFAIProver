# Byte encoding, transcript checking and SSA register renaming

The first proofs concern the pure functions `bin.u8` and `bin.uleb128` in
`examples/selfhost.wire.json` at BAIFAI commit
`92054d7585a73d4b097bd2fd422bffffcf3c63d6`. A word is its unsigned
64-bit pattern. This includes the bit patterns of negative signed inputs.
A byte is an integer in the interval 0 through 255.

## What to compare on paper

Use the declarations with these exact node identifiers.

| Name | Node |
| --- | --- |
| bin.u8 | `490121cf9c89521841a94fc8f50c11fed517296459673909611d7dadd5ae4de3` |
| bin.uleb128 | `82ee97e6aea86358509d90c1b2cf925f82d8c78eeed009a01821cd5208636c4a` |
| bin.read_uleb128 | `4be45599a38a9ed46c9f2819d510d2ce96f03d7d31f39c06206ab11912a714c8` |

The identifiers locate the declarations. Compare the actual instructions and
operands before using the arguments below. The source-to-model correspondence
is a manual transcription. The Lean proofs start with the transcribed models.

| Routine and block | Register meanings and transfers |
| --- | --- |
| u8 B0 | %0 is the table printed in Guest.lean. %1 is the input AND 255, %2 is %1 plus one modulo 2⁶⁴. %3 requests the half-open slice [%1,%2). Match sends failure to B1, success to B2. |
| u8 B1, B2 | B1 returns empty bytes. B2 returns the slice passed as its block parameter. |
| uleb128 B0 | %0 is input AND 4294967295, %1 is empty bytes. Jump to B1 with %0, %1, 6. |
| uleb128 B1 | %2, %3, %4 copy the remaining word, byte accumulator and decreasing counter. %5 is %2 AND 127. %6 shifts %2 logically right by 7. %7 tests %6 ≠ 0. True goes to B2, false to B3. |
| uleb128 B2 | %8 is %5 OR 128. %9 calls u8 on %8. %10 appends %9 to %3. %11 subtracts one from %4. Jump to B1 with %6, %10, %11. |
| uleb128 B3 | %12 calls u8 on %5. %13 appends %12 to %3. Return %13. |

Use exact word operations, half-open slices, immutable concatenation and pure
calls with sufficient VM resources. The loop model uses a natural counter and
returns no result at zero. The proof below shows that this extra case cannot
be reached from an initial counter of six. Every actual subtraction therefore
agrees with wrapping subtraction.

## Pencil proofs

The theorem names here are relative to `BAIFAIProver.ULEB`.

**1. Byte lookup (`table_eq`, `u8_slice`, `u8_correct`).** In the sixteen
rows of the literal table, row r and column c, counting from zero, contain
the hex byte rc. Its index and value are both 16r+c. Each row runs from
column 0 to f, and the rows run from 0 to f. The table therefore has exactly
256 entries. For any input x, masking with 255 leaves i = x mod 256.
Then 0 ≤ i ≤ 255 and i+1 ≤ 256, so addition cannot wrap. The slice succeeds
and contains only entry i. Thus u8 returns the singleton [x mod 256].
No failure branch can run.

**2. Reference encoding (`encode`, `byte_range`).** For any natural n,
write n = 128q+r with 0 ≤ r < 128. Define E(n) to be [n] when q = 0,
and [128+r] followed by E(q) otherwise. In the recursive case 0 < q < n.
Induction on n proves termination and that every element is a byte.
The continuation flag is clear exactly on the final byte.

**3. Reader (`read_encode`, `roundtrip32`).** With k+1 slots, reject
empty input and any leading item outside the byte range. In the last slot
reject bytes ≥16. A byte b below 128 returns b and the untouched tail.
For b ≥128 recursively read the tail with one fewer slot. If that returns q
and some suffix, return (b−128)+128q and that suffix. Zero slots always
fail. This mathematical reader describes the seven-bit payload and the
fifth-byte overflow guard. Its return convention is an unconsumed suffix
instead of an absolute offset.

For every k ≥ 0, n < 16·128ᵏ and every suffix T, reading E(n) followed
by T with k+1 slots returns (n,T), and E(n) has at most k+1 bytes.
When k = 0, n < 16 fits the last slot. For k > 0 the one-byte case
is immediate. Otherwise q < 16·128ᵏ⁻¹. The induction hypothesis on q
returns the same suffix and consumes at most k bytes. The leading byte
contributes r, reconstructing r+128q = n in at most k+1 bytes. Set k = 4,
since 16·128⁴ = 2³².

**4. Minimality (`shortest`, `guest_minimal`).** For every accepted input
X returning (n,T), the length of E(n) plus the length of T is at most the
length of X. Induct on available slots. Zero slots accept nothing.
A terminating first byte uses one byte, which is exactly E(n)'s length.
For a continuation b followed by a successful read of q, we have
n = b−128+128q and 0 ≤ b−128 < 128. If n < 128, E(n) has one byte,
and the input already consumed at least that many. Otherwise n div 128 = q,
so E(n) uses one byte plus the length of E(q). Apply the induction hypothesis
to the tail. This permits a reader to accept a redundant encoding such as
80 00 for zero, while the writer emits just 00.

**5. Encoder invariant (`loop_correct`, `guest_correct`, `guest_roundtrip`).**
For every word x and byte accumulator A, if the rank is at least the length
of E(x), the model returns A followed by E(x). Induct on the rank. At zero
the premise is impossible. Otherwise B1 computes r by masking with 127
and q by logical right shift. If q = 0, B3 appends the singleton [r] by
step 1 and returns. Otherwise r has bit 7 clear, so OR 128 is r+128.
B2 appends that byte. The remaining encoding E(q) needs exactly one fewer
byte, so the induction hypothesis applies at the decremented rank.
Concatenating gives A followed by E(x).

At entry the mask gives n = x mod 2³². By step 3, E(n) needs at most five
bytes. Each visit emits one byte and every continuing visit reduces the
remaining length by one. Consequently even rank five suffices. Starting
with six, at most four back edges occur, and the smallest visited counter
is two. Combine steps 3 and 4 with this result for the round trip with
arbitrary suffix and the minimal output length.

**6. Example (`example300`, `rows300_ok`, `rows300_bad`).** Since
300 = 128·2+44, the first visit appends 44+128 = 172 (hex ac).
The next header has rank 5, remaining word 2 and accumulator [ac].
Since 2 = 128·0+2, the second visit returns [ac,02]. The reader computes
44+128·2 = 300. Replacing ac by ad in the proposed first successor fails
the local comparison even if the claimed final output remains [ac,02].

## What a checked transcript establishes

In `BAIFAIProver.Trace`, a deterministic rule gives either one successor
or no successor. The latter denotes a terminal state whose contents must
distinguish success from failure. Given a start state and a list of deltas,
apply each delta to the current state and require the entire reconstructed
state to equal the rule's successor. Missing states and failed comparisons
reject. A matching prefix can still end in a nonterminal state.

* `sound` proves that acceptance with m rows and final state t implies
  exactly m applications of the rule from the start give t. The empty list
  preserves the start. For a nonempty list the first comparison fixes the
  successor, and induction on the remaining list gives the conclusion.
* `join` proves two accepted pages compose when the first ends at exactly
  the start of the second. Induct on the first page, keeping its last state
  fixed. Each matching row reduces the argument to its remaining rows.
* `complete_agree` proves that two accepted transcripts starting from the
  same state and both ending at terminal states have the same length and
  final state. Determinism fixes each common step. If either record were
  longer, it would have to leave a terminal state, which has no successor.
* `ULEB.checked_output` applies this rule to the encoder. A state is either
  a B1 header with rank, word and accumulator, or a completed return.
  Each row represents a whole visit. Associate each header with its modeled
  loop result and each completed state with its returned bytes. Unfolding
  the loop once shows that each successful transition preserves this result.
  Induct over all rows, then apply step 5 at the initial header. Every
  accepted record ending in a return gives E(x mod 2³²).

These statements do not authenticate historical executions. They also leave
the full wire parser, binary decoder, VM implementation, host and recorded
builds outside the proof. The reference reader has its own definition.
Its relationship to the exact instructions of `bin.read_uleb128` has not
been proved. A visit transcript cannot certify each underlying instruction.

## Compiler transformation proof

The theorem names below are relative to `BAIFAIProver.SSA`. The model
covers the successful renaming path of `ir.canonicalize_region`, node
`51fceb261a571eecbbdfccbe36e7c5052f1944f4e9a466689ceb37e73b2bc4a3`
at the same revision. Blocks 0–8 collect instruction destinations in
block and instruction order. The duplicate case returns the original
region. Blocks 9–16 construct the result subject to successful lookups.
`ir.remap_op` looks up operands of tag 6 and leaves other kinds alone.
Compare also `Region::canonicalize` in src/ir.rs, lines 763–824, and
parallel block transfers in src/vm.rs, lines 700–760.

**Statement.** Let D list the distinct instruction destinations in traversal
order. Every referenced register must be in D. Assume the same program
locations and control-flow edges in both versions. Literal values and
external inputs are fixed. Each primitive is a deterministic operation
on its operand values and cannot inspect register names. A branch selector
maps its input value to a chosen arm and any leading block arguments.
For every initial machine state and every natural number n, taking n steps
after renaming is the same as taking n steps and renaming the resulting
state. If the original returns a value or traps with a reason, the renamed
version does so in the same number of modeled steps with the same value
or reason.

1. **Numbering** (`dense`, `injective`, `onto`). Give each name its
   zero-based index in D. Indexing D at that position returns the name.
   Conversely each position contains a name whose first occurrence is
   that position, by distinctness. These maps are inverses. The numbering
   is injective and fills precisely the integers from zero up to, and
   excluding, the length of D.
2. **State relation** (`state`, `read_arg`, `read_args`). Keep the
   program counter and block parameters unchanged. At new slot i store the
   old content of D[i], including the possibility of an unwritten register.
   A renamed register read returns its original content by step 1. A fixed
   value or block parameter read is unchanged. Induction on an operand list
   gives equal values in the same order or failure at the same position.
3. **Writes** (`write_same`). Writing v to a destination d changes only
   the slot for d. New slot i is the renamed destination exactly when
   D[i] = d, by the inverse laws. In this case both files now contain v.
   At every other slot the prior relation holds. Unchanged primitive
   operations see identical arguments, so they yield the same v or fail
   together.
4. **Transfers** (`transfer_same`, `perform_same`). Evaluate every
   argument against the old register file and old parameter vector,
   then replace the entire vector at once. Step 2 gives identical vectors
   even for a swap. A selector receives the same value and chooses the
   same arm and payload. Target order is preserved, so a missing arm also
   agrees. A return reads the same value and a trap retains its reason.
5. **Finite execution** (`step_same`, `run_same`, `dense_preserves`).
   The same location supplies corresponding instructions, or both lookups
   fail. Steps 2–4 establish the relation after one transition. With zero
   transitions it holds by construction. Induct on the remaining count
   after the first transition. A missing successor prevents both runs
   from proceeding. A completed state has exactly the same outcome after
   renaming. This argument allows repeated visits to a block.

**Example.** Number destinations [91,7] as [0,1]. Start with parameters
[1,9]. Copy parameter 0 to register 91. Jump with parameters [^1,^0],
giving [9,1]. Copy parameter 1 to register 7. Use its value 1 as the arm
index with leading payload 42. That arm forwards register 91 and current
parameter 0, producing [42,1,9]. Returning parameter 2 gives 9 in both
versions. Sequentially overwriting the old parameter slots during the swap
would give [9,9] and select a missing arm.

**Boundary.** The mathematical code is a map from instruction positions to
actions. The type of register names enforces membership in D. A faithful
translation of the actual region, its destination order and the primitive
semantics is an external premise. The proof does not show that the guest
or Rust scanner constructs this map, that malformed inputs preserve their
diagnostics, or that the checker establishes dominance. It excludes
resource accounting, effects, calls with visible intermediate states,
loop-contract bookkeeping and type normalization. An instruction count
here is specific to this model.

## Optional Lean replay

Run `make verify` from the project root. The proof command copies these
sources into an empty build directory, builds with Lean 4.37.1 and checks
the exact list in claims.txt. A fresh build matters because the Bridge
module embeds pilot-300.txt. Editing only the transcript can leave a cached
build unchanged. The project uses the bundled standard library.

The optional `make replay` sends the same proof export to Lean's checker
and Lean4Lean. The 51 named declarations comprise 50 theorems and the dense
numbering definition. Their dependencies include library declarations.
Both checks still require matching the statements and models to the task.

The project introduces no axioms. Some proofs use Lean's standard
propositional extensionality, classical choice and quotient soundness.
The audit displays them as `propext`, `Classical.choice` and `Quot.sound`.
