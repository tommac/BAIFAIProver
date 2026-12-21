# Command reference

Run from the companion checkout with `P=target/release/baifaiprover` after `make build`. Substitute actual paths for capitalized placeholders. Create parent directories before recording. Keep the source checkout with the binary. The Rust executable locates its Python tools at the original build path.

## Read a program

```text
explain SOURCE [--function NAME] [--binary FILE.bf] [--record DIR]
               [--rows FIRST:LAST] [--format markdown|json|html] [--out FILE]
explain --book --out FILE.html
inspect FILE.bf
```

Use `"$P" explain` or `python3 -B tools/explain.py`. Static readings require only Python. The book and recorded walkthroughs require the recorder. See [BAIFAI Reader](READER.md) for supported syntax and worked examples. `inspect` decodes an image and prints the byte count, node and alias counts, image digest and instruction listing. It does not run the module.

## Record one invocation

```text
record COMPILER.bf WIRE.json [options]
record MODULE.bf --entry NAME [--arg N ...] [options]
check DIR
resume DIR
audit DIR [--compiler-source SOURCE.json]
manual DIR [--input N]
```

| Option | Meaning |
| --- | --- |
| `--out DIR` | Create a new directory. Default is `build-record`. |
| `--entry NAME` | Select an alias. The default `selfhost.compile_wire_to_bf` takes the exact bytes of a wire JSON file. |
| `--arg N` | One signed decimal 64-bit argument per occurrence, in order. For a zero-argument function omit this flag. |
| `--compress` | Use zstd for trace volumes. Leave off for `manual` and the primer. |
| `--max-steps N` | Function tick budget, default 500,000,000. Contract budget is the larger of 500,000 and eight times the budget, capped at the largest unsigned 64-bit value. |
| `--max-depth N` | Allowed frame count, 1 through 4,096. Default 4,096. Root depth is zero. |

The companion runs the pure profile in the [rulebook](RULES.md). It accepts integer entry parameters and ordinary results of integer, Boolean, unit or byte-string type, plus the compiler's special result convention. Guest tests and effectful calls are unsupported. Compiling a module containing I/O instructions is distinct from running it.

- `check` reexecutes from the beginning, comparing the listing, trace, receipt and returned bytes. It can succeed for an accurately recorded rejection or failure.
- `audit` runs `check`, reconstructs the executable from source and, for a returned compiler image, checks its correspondence to the recorded input. The two pinned compilers are recognized automatically. Supply the matching wire file for other images. For the archived encoder it additionally invokes the specialized manual calculation, which needs the uncompressed default configuration.
- `manual` checks the archived seed's byte encoding routine using separately written rules. Default input is 300. It requires the exact seed and default run limits.

### Status and recovery

`result.json` seals the run. Read its `status` and `value`. A normal return has status `returned`. A compiler diagnostic has status `rejected`. A modeled stop such as a failed contract or exhausted budget has status `failed`. A missing receipt means the run is incomplete.

Rust `record` and `resume` exit 0 for a return, 1 for a sealed rejection or failure, and 2 for a recorder error such as bad arguments, an unsupported result format or a filesystem error. `check` exits 0 on agreement and 2 on a recorder error or discrepancy. Python-backed commands through the Rust launcher return 0 on success and normally 1 for a child command error. Always check diagnostics and output completeness.

If recording stops before sealing, preserve the directory. Ensure no other process is writing there. Run `"$P" resume DIR`. It requires the input, image, configuration, trace directory and a contiguous prefix of correctly named volumes. It moves unfinished temporary files aside, recomputes the prefix and compares it before extending the record. A sealed receipt requires `check`. On a gap, changed input or mismatched volume, retain the suspect files and start in a new location. A higher limit changes the invocation and requires a new record.

## Reconstruct and compare

```text
correspondence WIRE.json [BINARY.bf | --emit NEW.bf] [--out LEDGER]
bootstrap [--fixtures archived|current | --revision COMMIT] [--repo DIR]
          [--out DIR] [--verify | --resume]
passes RECORD_OR_BOOTSTRAP ...
impact BEFORE.json AFTER.json
coverage [--dir DIR]
prove [--export FILE.ndjson]
```

- `correspondence` requires exactly one of the binary positional argument and `--emit`. It reports field ranges and bytes to standard output unless given `--out`. Its destination files can replace existing files. Use fresh names.
- `bootstrap` defaults to revision 7 in `../baifai` and `bootstrap-record`. Use `--fixtures` for a standalone checkout. `--resume` reuses the same selection and output path after an interruption. `--verify` without a selector checks the saved archive against its own inputs. To compare against another copy, specify `--fixtures` or `--revision` with `--repo`.
- `passes` prints inclusive call intervals for successful builds by the two pinned images. `impact` compares wire declarations and the union of both call graphs. `coverage` inventories receipts under `output` by default and lists proof gaps. None of these three commands performs a full replay.
- `prove` checks the Lean library, byte bindings and the explicit dependency list. `--export` additionally checks both replay tools and saves the common proof export to a new file. See [reproduction instructions](REPRODUCE.md).

## Print and compare

```text
print DIR [--out DEST] [--format text|pdf] [--trace-volume N]
          [--compiler-source SOURCE.json] [--history HISTORY]
print PILOT --primer --out FILE.pdf
check_paper DIR TEXT_EDITION [--compiler-source SOURCE.json] [--history HISTORY]
```

`print` replays the record before making a new edition. Default destination is `print-record`. The full edition includes rules, byte tables, listings, numbered rows, results and mathematical arguments. Supply source for a different image. `--trace-volume` selects one volume starting at 1 and omits supporting sections. PDF output is split into files of at most 400 pages per section. The primer accepts only the archived 300 example and runs its dedicated check.

`check_paper` compares a complete text edition with its record, inputs and the exact version of the printed documents. It checks the page sequence, reconstructed byte tables, trace contents and index. It does not check a PDF or replace `check`. Include the same history option used to generate the text. Compare a physical print separately for missing pages, clipping, ambiguous characters and correct order.

## History and host

```text
history --repo REPO --revision TIP --out DIR
history --verify DIR --revision TIP
history --restore DIR --revision ID --out SNAPSHOT
history_paper DIR --tip TIP (--out NEW_DIR | --check EXISTING_DIR)
revisions [--history DIR] [--current FILE.bf] --out REPORT.json
```

Follow the [Git archive procedure](HISTORY.md) for complete pins and exact object editions. Only `revisions` builds and executes the recovered Rust hosts. Its allowlist and cache requirements are described in [host reconstruction](REVISIONS.md).

## Common problems

| Symptom | Action |
| --- | --- |
| Cargo cannot resolve a package offline | Run `cargo fetch --locked` with network access in the matching source tree. Keep the lockfile. |
| Reader shows no recorded run | Choose a function marked with a dot or attach a record of that exact executable and entry. |
| Unknown binary | Supply its matching wire JSON followed by `--binary FILE.bf`. Use `inspect` if only the executable is available. |
| Unsupported compact expression or tied recursive fingerprints | Inspect the source and profile. Do not treat a partial reading as a complete translation or assembly. |
| Tip missing | Use a reachable tip for history, or bundled fixtures for the two guest reconstructions. |
| Record differs from paper | Check the source, edition version, history option and the first reported difference. Keep both sets of evidence. |
| Low space | Choose a larger destination before starting. For an existing trace, export one volume at a time. |
