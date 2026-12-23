# BAIFAIProver

**Tom Maciejewski** ([tom@certXiv.org](mailto:tom@certXiv.org)) is the creator and developer of both [BAIFAI](https://github.com/tommac/baifai) and BAIFAIProver.

BAIFAIProver is available under the [MIT License](LICENSE). You can use, modify and sell the software, including in commercial and closed-source products. Keep the copyright and permission notices in copies or substantial portions of the software. See [source credits](NOTICE.md) for the bundled BAIFAI examples.

Read a [BAIFAI](https://github.com/tommac/baifai) program in plain English, follow it one instruction at a time, and check the compiler's work on paper. This companion runs separately from the language repository.

**[Try BAIFAI Prover on baifai.dev](https://baifai.dev/prover/)** or [open the online Reader](https://baifai.dev/prover/reader/). To use the [offline Reader](reader/BAIFAI-Reader.html), download the raw HTML file and open it in a current browser. It contains the guide, both compiler versions and seven worked runs. Everything stays on your machine. To read directly on GitHub, try [factorial](docs/FACTORIAL.md), [guarded division](docs/COMPACT.md), [the four compiler passes](docs/COMPILER-ENTRY.md) or [all 51 rows of a byte calculation](docs/ENCODE-300.md).

## A first example

In `math.factorial`, the row `[1,"sub","$0",1]` means “subtract one from the input and save the answer in register %1.” The next instruction calls the same function with that smaller number. When the input is 5, the inner call returns 24. On recorded row 105, the caller multiplies 5 by 24 and gets 120.

| Question | Where to look |
| --- | --- |
| What does this function do? | In the [Reader](docs/READER.md), search by name or idea. The summary gives its purpose, inputs and calls. |
| What happens on each line? | **Line by line** pairs the code with English. Select a byte address to see the source path and byte range. |
| Which path ran for this input? | Choose a function marked with a dot, then **Follow a run**. Step forward or jump straight to a row. |
| Can I check the arithmetic without a computer? | Print the [four-page example](evidence/Compiler-calculation.pdf). Use its table to check how 300 becomes the bytes `ac 02`. |
| What has been proved? | Read the [proof scope](docs/OBLIGATIONS.md) and [Lean audit](evidence/lean-audit.txt). |

[![The BAIFAI Reader pairs each factorial instruction with a plain-English explanation](docs/reader.png)](docs/READER.md)

## What is verified

The recorder produces a finite derivation of one execution under the [published rules](docs/RULES.md). Given the complete printed edition, a reader can calculate each next state from the preceding one, follow references back to the original values and compare every output byte. Reading the English summary or checking only selected rows leaves the rest of the derivation open.

| Evidence | Recorded result |
| --- | ---: |
| [Archived compiler](evidence/archived-bootstrap.json) and [maintained compiler](evidence/current-bootstrap.json) | 13 runs, 808,536,085 rows replayed |
| [Maintained compiler compiling itself](docs/RESULTS.md) | 171,823 output bytes, identical across three generations |
| [Historical assemblies](evidence/revisions-latest.json) | 46 byte comparisons matched across 9 revisions |
| [Lean proof inventory](formal/claims.txt) | 50 theorems and one definition audited |

The compiler entry proof establishes pass order and error propagation. Its semantic preservation conclusion depends on the individual pass specifications. Proving the actual bodies of all four passes and their correspondence with the complete VM remains open. A reconstructed build also cannot authenticate an unrecorded historical execution.

## Try it from a fresh clone

The [download guide](https://baifai.dev/prover/#downloads) has the latest source ZIPs and tested first runs for both projects. Extract the [Prover archive](https://github.com/tommac/BAIFAIProver/archive/refs/heads/main.zip) and open a terminal inside `BAIFAIProver-main`, or run `git clone https://github.com/tommac/BAIFAIProver.git` and enter `BAIFAIProver`. The examples below run independently of the [language toolchain](https://github.com/tommac/baifai).

The four-page PDF and the offline Reader are ready to open. For a new translation, Python 3.9 or later suffices.

```sh
python3 -B tools/explain.py fixtures/reading.bfc --function safe_div
python3 -B tools/explain.py fixtures/current.bf2.json --function selfhost.compile_wire_to_bf --out output/compiler.html
```

For a recorded calculation, install a C11 compiler (`clang`) and `make`, and use the following commands from the project root. The Makefile compiles the zero-Rust pure-BAIFAI + freestanding C11 recorder offline. Use a new output path on repeat runs.

```sh
make build
P=target/release/baifaiprover
mkdir -p output
"$P" record fixtures/seed.bf --entry bin.uleb128 --arg 300 --out output/pilot
"$P" audit output/pilot
"$P" explain fixtures/seed.wire.json --record output/pilot --out output/300.html
```

Expect `ac 02`, 37 functional steps, no contract steps and 51 total rows. The [reproduction guide](docs/REPRODUCE.md) covers dependencies, compiler bootstrapping, fresh proof replay and the full printable editions.

## Documentation

| Guide | Contents |
| --- | --- |
| [BAIFAI Reader](docs/READER.md) | Reading key, examples, compact syntax, wire JSON, recorded paths and exports |
| [Lean and AnTT](docs/PROVERS.md) | Proof assistant decision and a proposed cross-check for the byte decoder |
| [Website](website/README.md) | Build the public section, integrate it into site releases and check the result |
| [Reproduce the results](docs/REPRODUCE.md) | Installation, tests, packaged examples, full builds and disk requirements |
| [Command reference](docs/COMMANDS.md) | Inputs, outputs, exit status, recovery and troubleshooting |
| [How the system fits together](docs/ARCHITECTURE.md) | Modules, file formats, boundaries and how to extend the reader |
| [Pencil audit](docs/PILOT.md) · [Rulebook](docs/RULES.md) · [Review sheet](docs/REVIEW.md) | Manual checks from byte offsets to the final result |
| [Evidence and history](docs/RESULTS.md) · [Git archive](docs/HISTORY.md) · [Host reconstruction](docs/REVISIONS.md) | Original pins, historical changes and the difference between records and reports |
| [Entry function](formal/Pipeline.md) · [Encoding and renaming](formal/README.md) · [Exact trace](formal/Pilot.md) · [Division](formal/SafeDiv.md) | Mathematical arguments, formal models and their assumptions |

The repository includes exact compiler fixtures, compact examples, small evidence reports and the self-contained Reader. The original full archives and printable volumes occupy about 14 GiB and stay outside Git. A clone can reconstruct both guest compiler generations from the bundled inputs. Rebuilding the nine historical Rust hosts requires the corresponding Git objects.
