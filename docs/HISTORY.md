# Compiler history

From the BAIFAIProver root, use Python 3.9 or later and local Git. Each output directory must be new and outside the compiler checkout.

The full example requires the nine reviewed commits, including three local revisions beyond the originally published history. The same pin applies to capture, verification and the paper edition.

```sh
mkdir -p output
TIP=2184a5460c33cbfae1d86293f8a9c310427fb6c0
python3 tools/history.py --repo ../baifai --revision "$TIP" --out output/history-latest
python3 tools/history.py --verify output/history-latest --revision "$TIP"
python3 tools/history.py --restore output/history-latest --revision 92054d7 --out output/snapshot-92054d7
python3 tools/history_paper.py output/history-latest --tip "$TIP" --out output/paper-history
python3 tools/history_paper.py output/history-latest --tip "$TIP" --check output/paper-history
```

To reproduce the first six commits, set `TIP=8a48fabf3a9cde94c205569286c2a66330f01dd7` instead. Choose fresh output paths and restore a revision within that archive, such as `8a48fab`. The first seven end at `92054d7585a73d4b097bd2fd422bffffcf3c63d6`. See the [results table](RESULTS.md) for which inputs exist at each point. The [paper rules](../tools/history_paper.md) describe how to reconstruct Git objects on paper.

For a later archive supply the full expected tip from an independent source. Omitting the pin checks internal consistency only. Restore accepts `HEAD`, a full commit ID or a unique prefix of at least seven characters. Both operations work offline without Git or the original checkout. Neither executes any restored code.

Read `HISTORY.md` in the output for the chronological sequence from parents to children. Each commit has a comparison against every parent, including both sides of merges. Root comparisons start from an empty tree. The ledger lists review prompts based on changed paths. New paths may require additional obligations. History, successful builds, and semantic proofs are distinct evidence. This tool records the first. It assigns no proof credit and never marks a build as replayed.

`history.json` contains the complete path changes, Git modes, object IDs, categories, obligations and coverage gaps. The files in `changes/` are review aids. Line endings are normalized for display and binary files or very long lines are summarized. The exact commit, tree and file bytes are stored once each in `objects/<Git ID>`, with Git's object header omitted. Verification rederives the commit graph, all reachable object IDs, path comparisons, ledger and manifest. A failed archive can leave incomplete output. Only use an archive after successful verification.

Only committed data reachable from the selected tip is captured. A missing object or unsafe filename stops the operation. Links, submodules, and case-colliding paths are unsupported. Recovered trees contain regular files with tracked executable bits and no Git metadata. The archive includes historical files, commit messages and author information. Review it before sharing.

Run the independent fixture tests with `python3 tests/test_history.py`.
