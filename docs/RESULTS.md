# Evidence and results

These are reports of completed reconstructions. To check an execution from first principles, obtain or [regenerate](REPRODUCE.md) its full inputs, rules, and numbered rows. The short reports identify what to compare. They cannot substitute for those rows or attest to an original historical machine run.

## Three useful starting points

| Calculation | Inputs | Checked result |
| --- | --- | --- |
| [Byte encoding](PILOT.md) | Archived seed, `bin.uleb128(300)` | [51 rows](../formal/BAIFAIProver/pilot-300.txt), 37 function steps and [two bytes](../evidence/pilot-result.json) `ac 02` |
| [Compiling core](REPRODUCE.md#record-one-build) | Archived seed, `core.wire.json` | [783,279 rows](../evidence/core-result.json) and 1,230 bytes, identical to `core.bf` |
| [Compiling the maintained compiler](COMPILER-ENTRY.md) | Maintained image, original pooled source | 142,373,905 rows, 285 volumes and 171,823 bytes. The full text edition with the development ledger contains 2,703,910 pages. |

## Guest builds

| Chain | Self-builds | Example builds | Total rows | Compiler bytes |
| --- | ---: | ---: | ---: | ---: |
| [Archived](../evidence/archived-bootstrap.json) | 2 | 4 | 347,619,003 | 169,121 |
| [Maintained](../evidence/current-bootstrap.json) | 3 | 4 | 460,917,082 | 171,823 |

All 13 recordings were replayed using the companion VM and compared row by row. The [archive check log](../evidence/archive-checks.txt) includes the Git-pinned runs. Both sets of records also replayed against the bundled inputs. The independent Python assembler reconstructed the output bytes. Replay can repeat a VM defect. A fixed point means these generations reproduced the same compiler image on the named inputs. It leaves preservation of program behavior open.

### Follow one build through the compiler

Read the [entry function](COMPILER-ENTRY.md) alongside the [pass index](../evidence/pass-index.txt). In maintained stage 2 the image begins by taking 434,755 input bytes. These intervals include nested calls. Rows in the gaps are the outer function's own work.

| Rows, inclusive | Call | What to track |
| ---: | --- | --- |
| 4–27,616,782 | `wire.parse_document` | Read the wire document and its type pool. |
| 27,616,787–98,197,476 | `hash.integrate_wire_doc` | Resolve declarations and references into the candidate module. |
| 98,197,481–114,878,128 | `check.check_module` | Check the candidate before encoding. |
| 114,878,133–142,373,900 | `bf.encode_module` | Encode that same candidate, producing the bytes defined on row 142,373,898. |

The last five rows deliver the result to the caller and halt. Trace references identify earlier values. A new reviewer must carry the complete state across pass and volume boundaries.

## Nine revisions of BAIFAI

The [history edition](HISTORY.md) ends at `2184a5460c33cbfae1d86293f8a9c310427fb6c0`. Its 3,344 object pages cover 279 Git objects. Object numbers and page numbers below refer to that edition only. The [host comparison report](../evidence/revisions-latest.json) gives full commit identifiers and input digests.

**The archived compiler image and source first appear in revision 2 and are byte-identical through revision 9.** The maintained compiler source first appears in revision 8. The host VM and compact frontend have their own revision histories. An unchanged compiler image alone cannot justify carrying over a host execution claim.

| No. | Commit | Changed paths | Host matches | Guest sources | VM file | Compact frontend |
| ---: | --- | ---: | ---: | --- | --- | --- |
| 1 | `581167a` | 76 | 4 | None | O0097 | Absent |
| 2 | `e66bf62` | 15 | 5 | Archived | O0012 | Absent |
| 3 | `09ac555` | 24 | 5 | Archived | O0012 | O0045 |
| 4 | `2e77f90` | 1 | 5 | Archived | O0012 | O0045 |
| 5 | `518a0e4` | 20 | 5 | Archived | O0012 | O0088 |
| 6 | `8a48fab` | 4 | 5 | Archived | O0012 | O0088 |
| 7 | `92054d7` | 4 | 5 | Archived | O0012 | O0254 |
| 8 | `c3716bd` | 34 | 6 | Archived and maintained | O0031 | O0062 |
| 9 | `2184a54` | 26 | 6 | Archived and maintained | O0031 | O0062 |

Changed paths compare each revision to its parent, starting with an empty tree. The first seven rows cover the original history requested. The two additional rows make the maintained self-build and the subsequent benchmark revision visible.

## Connect each version to its evidence

- **Archived.** Find `examples/selfhost.wire.json` at O0276, octet pages 2871–3291. Find `examples/selfhost.bf` at O0237, pages 2392–2465. Compare these to the inputs for the [archived reconstruction](../evidence/archived-bootstrap.json), pinned to revision 7. The 169,121-byte seed built itself twice with matching output.
- **Maintained.** Find `compiler/compiler.bf2.json` at O0050, pages 443–633. Compare it to the 434,755 bytes in `02-input` of the [printed self-build](REPRODUCE.md#print-a-self-build), pinned to revision 8. The earlier seed built the maintained compiler from expanded types. Two further builds used the pooled source. [All three outputs](../evidence/current-bootstrap.json) contain the same 171,823 bytes.
- **Host.** See [the assembler report](../evidence/revisions-latest.json). Every revision contributed four byte comparisons for `core`, `io`, `holes` and `raytracer`. Revisions 2 through 9 also contributed the archived compiler. Revisions 8 and 9 each contributed a maintained compiler comparison against the companion reference. The total is 36 + 8 + 2 = 46. These comparisons are new builds from preserved sources. The host build steps are outside the guest VM trace.
- **VM.** Compare O0097 at pages 1160–1185, O0012 at pages 64–92 and O0031 at pages 161–189. The VM changed at revisions 2 and 8. Exact agreement on assembly output does not settle equivalence of these implementations.
- **Compiler changes.** Use the [change review](../evidence/impact.json) to locate altered functions and dependent callers. The [pass index](../evidence/pass-index.txt) gives the row intervals of all four top-level calls in every recorded bootstrap run. The [mathematical argument](../formal/Pipeline.md) states exactly which pass obligations remain.

The history archive's own replay fields describe only the history extraction step. The [separate archive check](../evidence/archive-checks.txt) replays the two pinned compiler generations and their examples. The other historical revisions have no separate recordings of their original machine runs. Byte equality permits comparison with a named reconstruction under the same recorded rules and inputs. It cannot establish that the historical machine ran those steps.

## What to review next

The [change review](../evidence/impact.json) identifies three additions, ten directly changed declarations and seven more callers affected by those changes. It automatically transfers zero proofs. The [coverage inventory](../evidence/coverage.json) lists recorded runs and reachable guest functions. Its replay field deliberately stays unverified because the inventory reads receipts without replaying them.

The [Lean audit](../evidence/lean-audit.txt) lists 50 theorems and one definition. [Pipeline](../formal/Pipeline.md) proves properties of the entry model subject to explicit pass contracts. The [pilot](../formal/Pilot.md), [division](../formal/SafeDiv.md), [byte encoding and register renaming](../formal/README.md) arguments have their own boundaries. See [outstanding obligations](OBLIGATIONS.md) before drawing a conclusion about a different input, host or compiler.
