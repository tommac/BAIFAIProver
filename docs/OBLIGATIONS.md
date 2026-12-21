# What remains to be proved

The long-term claim concerns the actual compiler, the file it emits and the target VM. The current artifacts establish facts about particular runs and some reusable semantics. This page lists what would be needed for the general claim.

## Statement to aim for

Fix an edition of the language, a source profile, a compiler image C and an allowed host world W. For every accepted input X, if C returns the bytes Y, decoding Y must recover a well-formed target module. For each permitted entry, argument list, resource policy and initial world, compare the source and target sets of observations. Observations must distinguish returns and values, rejection, traps and diagnostics, capability requests and responses, and resource exhaustion. State which behaviors are promised for partial programs. A preservation result conditional on successful compilation leaves termination of compilation and completeness of acceptance open.

The first precise subgoal is pure, well-typed, closed Flat-SSA inputs, sufficient resources, a normal return or specified trap, and identical observable results. A proof about arbitrary timeouts would also need a cost relation. For divergent programs, compare finite prefixes and add a progress argument. Do not infer termination from agreement on finite executions.

## Outstanding dependencies

| Component | Current evidence | Required extension |
| --- | --- | --- |
| Semantics | Explicit paper rules for the recorded pure profile | Formalize the source and target independently, including contracts, limits, failure and effects. Establish determinism where specified. |
| Loader | Structural decoder with byte offsets and an independent encoder | Prove whole-file decoding and encoding correspond, including limits, pool indexes, minimal integers and rejected forms. Prove that the actual entry is bound to its decoded code. |
| Passes | A seven-block model with both byte layouts, and actual entry/return intervals | Prove each call's body implements its specification. Discharge the four hypotheses of Pipeline.preserves. Model propagation of traps and limits. |
| Parsing | Actual wire inputs, including the maintained type pool | Prove accepted syntax, desugaring and diagnostics. Specify compact syntax separately before extending to .bfc. |
| Linking | Independent reconstruction of supported node IDs, references and recursive groups. Abstract proof of dense renaming | Link the register numbering to the concrete scanner. Prove symbol resolution, recursive ordering, type substitution and alias behavior. Include the currently unsupported equal-fingerprint cases. |
| Static checking | Recorded executions on the corpus | Prove that successful checks establish the precise type, dominance, effect, partiality, rank and contract invariants used by the VM. State which claims need separate safety certificates. |
| Encoding | Mathematically checked byte lookup and unsigned LEB128 models, one exact instruction trace, independent .bf comparisons | Extend to signed encodings, every field and the full encoder. Relate each instruction implementation to the model. |
| VM | Pure recording VM and paper transitions | Prove transition refinement against the selected BAIFAI VM, including all live state and error paths. Prove correctness of the full journal representation and physical page boundaries. |
| Bootstrap | Two observed byte fixed points and pinned host comparisons | Bind the complete compiler source to its image with the same semantic preservation theorem. Justify the seed through an independently established construction. |
| Changes | Exact parent and file comparisons, plus a guest call graph | Associate every changed declaration with its specification, affected proofs, fresh build and a human decision on any changed behavior. Include dependencies outside the call graph. |

## Assumptions a reviewer must see

- The initial source, binary, instruction rules and externally expected revision have to be identified independently for an authenticity claim. Exact byte comparisons establish equality of the supplied copies. History and digest labels do not establish real-world identity, timestamps or original execution.
- The recorder assumes a well-typed, appropriately scoped pure program. It does not implement the original static acceptance gate. It rejects compiler images marked partial, effectful, certified or total. Guest effects cannot access the host. The paper rulebook lists resource caps. The host must have enough memory, storage, stack and time to complete recording. A missing receipt is incomplete.
- The independent Python encoder covers a named v2 wire subset. Tied recursive fingerprints, numeric call_scc input, certificates, genes and compact syntax are outside this check. The compiler may produce a recording whose output lies outside that profile. In that case the full correspondence edition cannot be sealed.
- Rust, Cargo, the OS, processor, storage, Python, Git, the PDF renderer and zstd are implementation dependencies of the relevant automated paths. Replay by the same recorder can reproduce the same defect. The two encoders can share a mistaken interpretation of the specification. The pencil route requires the actual printed data and human checks of the rules and calculations. It never requires trusting the result of a software checker.
- Lean checks statements about its definitions. Mapping those definitions to external byte arrays, pool meanings, VM rules and intended language behavior requires a separate check. Two checkers on the same export share the statement, serialization and mathematical assumptions. Proof names and counts alone say nothing about coverage.

## Reviewing a new revision

Archive a fresh tip with the history command. Verify the independent tip and every parent. Compare old and new compiler sources using the impact command. Read changes to the language definition, host VM, loader, dependencies and proof rules even if the guest graph is identical. Record each build with exact inputs and limits. Compare generations and emitted artifacts, recheck the proof inventory, and publish any disagreement as an open obligation in the local ledger. Retain earlier records unchanged. The companion has no hooks in the BAIFAI checkout and does not capture builds launched elsewhere.
