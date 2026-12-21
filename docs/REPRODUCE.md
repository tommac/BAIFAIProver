# Reproduce the calculations

Start at the repository root. Use new output paths for each attempt. The [four-page example](../evidence/Compiler-calculation.pdf), [pencil guide](PILOT.md) and [English readings](READER.md) are available immediately. The full records are generated locally.

## Choose what you need

| Goal | Prerequisites |
| --- | --- |
| Read the book | A current browser with JavaScript and `DecompressionStream` for gzip. Download the HTML and open it locally. |
| Translate a source file | Python 3.9+ with its standard library. Use `python3 -B tools/explain.py`. |
| Record and replay | Rust and Cargo, a native linker and Make. For compressed traces and the test suite install the `zstd` command. |
| Run tests | Also install Git, rustfmt and Clippy. Git fixture tests create disposable repositories. |
| Check Lean | Use [elan](https://github.com/leanprover/elan) and the version in [lean-toolchain](../formal/lean-toolchain). The proof library has no external Lake packages. |
| Export and replay proofs | `lake env` must find `leanexport`, `leanchecker` and `lean4lean` in the pinned environment. |
| Generate a PDF | Install ReportLab in the Python environment on `PATH`. The supplied book, text editions and proof replay do not require it. |

The recorded environment used macOS on Apple silicon, Python 3.9.6, Rust and Cargo 1.84.1, zstd 1.5.7 and Lean 4.37.1. The PDF was generated with ReportLab 4.4.10. Tool installation and cache population can require a network connection. The Makefile invokes Cargo with `--locked --offline`.

```sh
rustup component add rustfmt clippy
cargo fetch --locked
elan toolchain install "$(cat formal/lean-toolchain)"
(cd formal && lake env lean --version && lake env which leanexport leanchecker lean4lean)
make build
mkdir -p output
P=target/release/baifaiprover
```

## Check the implementation

```sh
make test
make prove
make replay
```

`make verify` combines `test` and `prove`. It does not generate the multi-gigabyte archives. Tests exercise valid runs, rejection, corruption, boundaries, interruption, independent assembly, translation, printed records and offline history using temporary files. Supply `make test BAIFAI_REPO=../baifai` to compare against the exact compiler commits too. Omit that variable if those commits are unavailable.

`prove` builds a clean copy, checks the declared axiom dependencies and compares the transcribed pilot, entry functions and guarded division against the fixtures. `make replay` additionally exports the selected declarations and invokes two checkers. To keep a copy, use `"$P" prove --export output/proofs.ndjson`. Read [the inventory](../formal/claims.txt) alongside [the scope](OBLIGATIONS.md).

## Create a small review kit

```sh
make reader
make package
python3 -m zipfile -t output/BAIFAIProver.zip
```

The first target regenerates `output/BAIFAI-Reader.html` with seven new executions. The second builds a separate ZIP with the checked-in Reader, source, evidence, fresh pilot and core records, a checked text edition of core, a maintained compiler image and a replayed proof export. Use `python3 -B tools/package.py --out output/another.zip` for a different destination. The kit omits toolchains, Cargo caches, historical Git objects and the two large bootstrap archives. After extracting, start inside `BAIFAIProver/`. For the existing examples run `check` or `audit` directly after building.

## Record one build

For the smallest recording use the [quick start](../README.md#try-it-from-a-fresh-clone). To see what happens when the archived compiler assembles a real program, use the following commands.

```sh
"$P" record fixtures/seed.bf fixtures/core.wire.json --compress --out output/core
"$P" audit output/core
cmp output/core/output.bf fixtures/core.bf
"$P" passes output/core
"$P" print output/core --out output/paper-core
"$P" check_paper output/core output/paper-core --compiler-source fixtures/seed.wire.json
```

Expect 783,279 rows in two trace volumes, 689,050 function steps, 2,468 contract steps and 1,230 output bytes. The text edition includes byte tables and printable rules. Print in fixed width with form feeds respected. Use [one worksheet per interval](REVIEW.md). For the short PDF, first create `output/pilot` using the quick start.

```sh
python3 -m venv .venv
. .venv/bin/activate
python3 -m pip install reportlab==4.4.10
"$P" print output/pilot --primer --out output/pilot.pdf
```

## Rebuild both compilers

Allow substantial time and disk space. Each new bootstrap checks for at least 9 GiB free. For both archives and a full maintained text edition start with 25 GiB or more free. The original artifacts together used about 14 GiB. Regeneration can temporarily require more. A single trace volume can already contain 500,000 events.

```sh
"$P" bootstrap --fixtures archived --out output/archived
"$P" bootstrap --fixtures current --out output/current
"$P" bootstrap --verify --fixtures archived --out output/archived
"$P" bootstrap --verify --fixtures current --out output/current
cmp output/current/stage1/output.bf output/current/stage2/output.bf
cmp output/current/stage2/output.bf output/current/stage3/output.bf
"$P" passes output/current output/archived > output/pass-index.txt
"$P" impact fixtures/seed.wire.json fixtures/current.bf2.json > output/impact.json
"$P" coverage --dir output > output/coverage.json
```

The archived edition compiles its own wire source twice. The maintained edition first expands the type pool for the older seed, checks binary equality under independent assembly and then uses the original pooled source twice. Both chains run the four example compilations. Compare the resulting `bootstrap.json` files with the [recorded reports](RESULTS.md). The fixtures have pinned checksums inside the companion. Independently authenticate the upstream inputs if provenance matters.

## Print a self-build

```sh
"$P" print output/current/stage2 --out output/paper-current
"$P" check_paper output/current/stage2 output/paper-current --compiler-source fixtures/current.bf2.json
```

This gives a complete computation without the optional change summaries. To include them, add `--history output/history-latest` to **both** commands at creation and comparison. Use a fresh directory. To print a single excerpt instead, use `"$P" print output/current/stage2 --trace-volume 1 --out output/first-volume`. That excerpt omits the other sections. The entire recording is still replayed before printing. The [command reference](COMMANDS.md) explains recovery.

## Reproduce the original history edition

The history review used nine local BAIFAI revisions. A checkout ending at the sixth commit cannot recreate the later Git objects. The two guest chains above remain available from the included files. With access to all nine commits, create `output/history-latest` and `output/paper-history` as described in [Compiler history](HISTORY.md). See [Historical host comparisons](REVISIONS.md) for the separate Rust rebuilds.

To reproduce the exact layout expected by `make verify-archives`, use the pilot, core, paper-core and bootstrap commands above. Use the following **in place of** the history-free self-build print command.

```sh
"$P" print output/current/stage2 --history output/history-latest --out output/paper-current
"$P" print output/pilot --history output/history-latest --out output/paper-pilot
make verify-history
make verify-archives BAIFAI_REPO=../baifai
```

The final target compares both chains against Git and checks the full text editions. It assumes those outputs already exist. It does not rebuild historical Rust executables. Preserve the exact rulebook, mathematical text and tool versions with any edition. A change in the printed prose can invalidate a paper comparison even when the VM computation is unchanged.
