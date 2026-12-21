# How BAIFAIProver works

The companion keeps separate answers to four questions. What did the source say? Which bytes represent it? What did this particular run do? Which mathematical claims hold for a class of runs? Each answer can be checked at a different level of detail.

```text
compact .bfc ---------------------------> English source guide
wire JSON ---- independent assembly ----> byte ledger and English guide
                      |                         |
                      v                         v
compiler.bf + input ---- recording VM ----> rows and result ----> English walkthrough
                              |                 |
                              |                 +----> printed computation
                              v
                     output.bf <---- independent assembly of the input

Git objects ----> revisions and parent comparisons ----> change review
      |                                       |
      +----> pinned host assemblies           +----> proof obligations
Lean models + transcribed bytes ----> named claims and proof export
```

## From a source row to the recorded calculation

Consider `[1,"sub","$0",1]` in [factorial](FACTORIAL.md). The source address is `declarations[2].body.b[2].i[0]`. The corresponding instruction starts at byte 499 in `core.bf`. The byte position stays the same during recursion. The argument changes with each frame. Filtering for byte 499 alone mixes distinct calls. Use the surrounding `ENTER`, `BIND` and `LEAVE` rows to tell them apart.

1. [correspondence.py](../tools/correspondence.py) accepts a v2 wire subset, resolves symbolic calls, finds recursive groups, assigns dense registers by region, orders nodes, interns types and constants and serializes fields. The ordered ledger pairs each field with its exact byte range. Reconstructing a binary is possible without invoking the guest compiler.
2. [explain.py](../tools/explain.py) indexes those fields by original declaration, region, block and row. [wire_words.py](../tools/wire_words.py) turns typed operand roles and operations into English. Source order and physical file order can differ. A byte label is a location in the reconstructed image until the bytes are compared with a supplied binary.
3. [decode.rs](../src/decode.rs) reads actual image bytes and preserves their offsets. [vm.rs](../src/vm.rs) interprets the supported calls and regions. [value.rs](../src/value.rs) defines runtime values and operations. [journal.rs](../src/journal.rs) numbers and seals the events. [main.rs](../src/main.rs) owns configuration, input binding, receipts, replay and the Python command bridge.
4. [trace_words.py](../tools/trace_words.py) checks the image identity and calls the recorder to replay the whole run. It reads the requested window and uses instruction addresses to connect actual arguments and results to source rows. The Reader never substitutes an English guess for a recorded operand.
5. [printing.py](../tools/printing.py) builds numbered sections, including the [rulebook](RULES.md). [check_paper.py](../tools/check_paper.py) decodes the printed hex and escaped trace and compares them to the raw files. [manual.py](../tools/manual.py) separately expands the archived encoder example. A human can use the printed arithmetic and [review sheets](REVIEW.md) without any of these tools.

## Files in one execution

| Path | Contents |
| --- | --- |
| `run.json` | Format version 1, entry, input and compiler SHA-256 identifiers, tick and depth limits, compression flag |
| `compiler.bf` | Exact executable, including for ordinary function calls |
| `input` | Exact compilation input bytes or a JSON array of signed arguments |
| `listing.txt` | Decoded program with decimal byte addresses |
| `trace/000001.txt` or `.txt.zst` | Sequential UTF-8 rows, up to 500,000 per volume. Each volume continues the preceding machine state. |
| `output.bf` or `output.bin` | Returned compiler bytes or ordinary byte result, if any |
| `result.json` | Terminal status and value, function and contract counts, rows and volumes, configuration digest and optional output length and digest |

Scalar results live in the receipt. Compound values can be addressed by their origin row. For example, `X2@48` refers to two bytes produced at row 48. To check them, find the operation and both inputs of that row. The row is a reference into the derivation, not an assertion that its contents are correct. See [the 300 example](ENCODE-300.md).

A sealed volume has a numbered name. A partial file has no standing as evidence. Replaying compares the decompressed rows including their numbering. The text edition uses 53 body lines per page and wraps trace rows at 108 columns. Section 04 carries the computation. Rows continue across pages, and a continuation line starts with two spaces, a plus and a space. The [command guide](COMMANDS.md) covers interruption and recovery.

## Reader internals and extension

The Reader has a second source path. [compact_words.py](../tools/compact_words.py) recognizes compact declarations, walks supported expressions and attaches descriptions to physical source lines. A single compact statement can represent many VM operations. Only a wire guide can display binary offsets. An unrecognized construct should be marked clearly and retain the source for inspection.

`explain --format json` exports a module with its title, profile, source digest and functions. A wire module includes an image digest and a flag for a supplied binary comparison. Each function contains its name, summary, basis, source, callers, calls and steps. A wire step has its path, region, block, half-open byte range, operation and text. A compact step has a line number. An attached `run` belongs to the entry function and includes a caption, status, total event count and selected rows. Nested calls retain their own addresses.

To extend the guide for a new compiler version, follow this procedure.

1. Compare the changed source with `impact` and read each changed body, including contracts and aliases. Generate a JSON reading. Copy the node key only after checking the reconstructed bytes.
2. Add the exact name, input labels in argument order and a short summary to [guide.json](../tools/guide.json). Keep previous entries needed by the archived compiler. A changed key, name or arity falls back to structure alone. Because the key describes normalized code, changes to formatting alone can retain the same key.
3. For a new operation, implement its English description and add tests for operand order, unusual values, error paths and locations. New wire or VM behavior also needs its own changes in the encoder, decoder, execution rules, trace tests and mathematical obligations. Text support alone cannot establish semantics.
4. Run `make verify` and `make reader`. Compare the generated book in `output` with the checked-in copy, inspect changed examples and open it offline on a wide and a narrow screen. Check search, calls in both directions, line locations, stepping and printing. Replace the checked-in copy only after reviewing it.

[The HTML template](../reader/template.html) embeds JSON. Large modules use gzip and base64. The source is displayed as text. No requests are needed to load code or examples. An HTML export may include the entire module even if one function is selected, so protect it like the original source.

## History, proofs and trust

[history.py](../tools/history.py) stores reachable Git objects and parent comparisons. [history_paper.py](../tools/history_paper.py) prints the exact objects. [revisions.py](../tools/revisions.py) rebuilds only reviewed historical hosts. [bootstrap.py](../tools/bootstrap.py) operates on guest images and fresh recordings. [passes.py](../tools/passes.py) locates outer calls in those recordings. [impact.py](../tools/impact.py) follows callers across old and new source graphs. The companion does not install hooks or change the language checkout.

[driver.py](../tools/driver.py) checks a temporary Lean project, the list of audited names, their reported axiom dependencies and selected external bytes. Lean contributes reusable proofs about the formal models. [Pipeline.lean](../formal/BAIFAIProver/Pipeline.lean) leaves the four pass implementations as hypotheses. The English guide and printed reports do not discharge them. The [proof obligations](OBLIGATIONS.md) describe the host assumptions and remaining work for the actual compiler and VM.
