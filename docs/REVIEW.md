# Paper review sheet

Copy this sheet for each interval. A reader can do every check with the printed edition, blank worksheets, and integer arithmetic.

| Item | Reader's entry |
| --- | --- |
| Edition and rulebook version | |
| Compiler revision, entry, input and compiler bytes located at | |
| External source of the expected revision or artifact, if any | |
| Scope chosen and assumptions accepted | |
| Volume and row range, both endpoints included | |
| Source of the incoming state or previous sheet number | |
| Unchecked dependencies, skipped ranges and reasons | |

## Derive one row

1. Write the expected row number. Read the top frame, active region and current instruction from the prior state. Consult the byte address and rule in the instruction listing.
2. Look up all operands in the old state. Follow references to full values, including nested payloads. Compute the new value and control transfer. Count a tick only as specified by R05.
3. Write the expected event. Compare every field to the record and update the worksheet. Save the caller across a call, and keep separate register worksheets for each frame and region.

| Row | PC and rule ID | Operand origins and values | Expected event | Matches |
| --- | --- | --- | --- | --- |
| | | | | |
| | | | | |
| | | | | |
| | | | | |

## Close the interval

| State at last checked row | Reader's entry |
| --- | --- |
| F, C, depth, active frame and region | |
| Next PC, incoming block and slots | |
| Live registers and compound value worksheets | |
| Pending returns, measures, invariants and prior loop ranks | |
| Next sheet number or exact HALT event and output location | |
| First discrepancy, expected and observed, with rule and row | |

Mark every conclusion separately. Leave unchecked boxes empty.

- [ ] I matched the input and compiler to independently identified bytes.
- [ ] I checked the wire representation against the compiler binary.
- [ ] I checked every transition in the stated range given the incoming state.
- [ ] I checked all predecessor sheets through the initial state, without gaps.
- [ ] I checked the final status, totals and every output byte.
- [ ] I independently derived the emitted binary from the wire input.
- [ ] I checked the specified history edges and file contents.

A discrepancy ends the supported prefix immediately before the disputed row. A recorded rejection can be accurate. A valid trace still requires a separate justification that the source semantics are the intended ones.
