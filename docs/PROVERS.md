# Lean and AnTT for BAIFAI

**Decision, 21 December 2026.** Keep Lean 4 as the reference proof assistant. Evaluate Anthropic’s AnTT on a narrowly specified second proof. No AnTT result is included in this release.

## What each tool can establish

A reader with the [printed calculation](../evidence/Compiler-calculation.pdf) can verify the arithmetic and VM events from the supplied code. A full paper audit also requires comparing the initial bytes, every intervening state and the final output. Choosing another proof assistant does not remove those steps.

Lean already checks the [encoder model](../formal/BAIFAIProver/ULEB.lean), [exact pilot](../formal/BAIFAIProver/Pilot.lean), [register renaming](../formal/BAIFAIProver/Rename.lean) and [entry model](../formal/BAIFAIProver/Pipeline.lean). The [audit](../evidence/lean-audit.txt) records two checker runs on one export. Both inherit the statement and the connection, where established, between definitions and external artifacts.

AnTT is the proof language used by [Rattle](https://github.com/anthropics/rattle#overview). Its [documentation](https://github.com/anthropics/rattle/blob/main/antt/README.md) describes declaration-level caching, parallel type checking, controlled unfolding and Rust embedding. Those features make it interesting for frequently edited compiler code. They do not give BAIFAI Rattle’s program semantics or its compiler proofs.

The maintainers label AnTT an unmaintained research preview. The [slow kernel notes](https://github.com/anthropics/rattle/blob/main/antt/docs/kernel/proved.md) describe a proof in Lean of translated rules under specific assumptions. They explicitly exclude surrounding code and state that the proof itself is unpublished. The [Mathlib translation notes](https://github.com/anthropics/rattle/blob/main/antt/mathlib/README.md#what-is-trusted) also distinguish a checked translation from proof that the translated statement means the same thing. These are important limitations for independent public review.

## A useful first comparison

Take the [open byte-reader question](../formal/README.md) for `bin.read_uleb128` and `bin.read_u8`. Start with a shared paper specification and independently formalize it in each system. For a finite byte buffer, a valid starting offset and adequate resources, the actual guest routines must return exactly the value and next offset specified by the model or fail on exactly the specified inputs. Define the relation between the unconsumed suffix and the next offset. State separately whether diagnostics must match.

| Bytes starting at the offset | Expected behavior of the guest routine |
| --- | --- |
| `AC 02 7F` | Return 300 after two bytes. Leave `7F` untouched. |
| `80` followed by end of input | Report truncation. |
| `FF FF FF FF 0F` | Return 4,294,967,295 after five bytes. |
| `80 80 80 80 10` | Report overflow in the fifth byte. |
| `80 00` | Consume two bytes and return zero. The [companion file decoder](../src/decode.rs) enforces minimal encodings and rejects this representation. |

The last case distinguishes permissive decoding from canonical encoding. Equating those specifications silently would give the wrong theorem. These are proposed cases for the experiment. They are not results of a completed port.

A useful comparison must bind each statement to the relevant guest instructions and show all assumptions. Check deliberate corruptions of the offset, fifth-byte rule and continuation branch. Compare the effort to prove and update the result, cold and incremental checking costs, size of the trusted components, and clarity of the paper argument. Count a result only after fresh kernel checks and a manual comparison of both statements. A faster build alone does not justify migrating the existing proofs.

The main priority remains [proving the actual passes and their relationship to the VM](OBLIGATIONS.md). Neither assistant can infer that relationship from matching bootstrap bytes.
