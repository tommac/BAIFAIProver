# Historical host comparisons

The optional check rebuilds the Rust assembler from each of nine reviewed BAIFAI commits through `2184a5460c33cbfae1d86293f8a9c310427fb6c0`. It executes only the assembly command on the recovered host. Guest execution transcripts, bootstrap fixed points and mathematical proofs have their own evidence.

Use Python 3.9+, a local Rust toolchain and a populated crates.io cache for the pinned Cargo.lock. The script takes two prerequisite artifacts, a complete [history archive](HISTORY.md) in `output/history-latest` for that tip and the companion's independent assembly of the maintained compiler source at `output/current.bf`. Run from the BAIFAIProver root with a new report filename.

```sh
mkdir -p output
python3 tools/correspondence.py fixtures/current.bf2.json --emit output/current.bf --out output/current-ledger.txt
python3 tools/revisions.py --out output/revisions-rerun.json
```

Skip the correspondence command if you already have the pinned image. This check executes recovered Rust code, so run it only for reviewed sources in an appropriate environment. The companion lockfile alone may not populate the historical crate cache. Run `cargo fetch --locked` inside a restored snapshot if those dependencies are missing.

Use `--history DIR` and `--current FILE` to select other locations for the same inputs. The script verifies the allowlisted history, restores each commit under a temporary directory, and checks the manifest and lockfile pins. A private Cargo home uses local sparse-index records and checksummed crate archives. The package is cleaned before each release build. Cargo must report that both the library and binary were compiled afresh. The two-job limit is shared by the one running build.

Each host assembles `core`, `io`, `holes` and `raytracer` with the checker cache disabled. Only `holes` enables partial assembly. Eight commits also include the archived self-hosting source and binary. The eighth and ninth commits additionally contain the maintained compiler source. Its reference comes from the companion project. A complete run therefore makes 44 direct comparisons with archived binaries and two with the companion reference. The report records the exact toolchain and all matched cases. A mismatch or incomplete run returns a failing exit status. Historical source and exact byte equality on these inputs leave general compiler correctness open.
