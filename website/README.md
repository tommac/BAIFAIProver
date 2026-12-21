# Publishing BAIFAI Prover

[BAIFAI Prover](https://baifai.dev/prover/) and [the Reader](https://baifai.dev/prover/reader/) are static pages. The code, tests and publishing inputs live in BAIFAIProver. The language checkout remains read-only. This section uses the site’s existing navigation, local font, theme and search. The calculator performs unsigned 32-bit arithmetic in the browser. The 51 recorded rows always belong to the archived run with input 300.

## Public downloads and first runs

The [homepage subsection](https://baifai.dev/#prover) leads to the [download guide](https://baifai.dev/prover/#downloads). Both source links point to GitHub archives of the current public `main` branches. The version badges describe the tested Cargo packages. The archives move with each push, so record the exact commits for repeatable work. Use the ZIP comment to identify the revision, for example `python3 -c 'import zipfile; print(zipfile.ZipFile("baifai-main.zip").comment.decode())'`.

For each release, download [BAIFAI](https://github.com/tommac/baifai/archive/refs/heads/main.zip) and [BAIFAIProver](https://github.com/tommac/BAIFAIProver/archive/refs/heads/main.zip) without GitHub credentials. Check the folder names, version badges and dependencies. Extract both into the same new directory and run each command block from that directory in a fresh shell. Use the results below to review changes before updating the copy.

| Check | Expected result at BAIFAI [753d85b](https://github.com/tommac/baifai/tree/753d85baa45fb0afd814c84032423709bc8de1d4) and Prover [2986874](https://github.com/tommac/BAIFAIProver/tree/29868746e7a9cf12c1a7411d2ccb59da3fda10bb) |
| --- | --- |
| Run the BAIFAI example | Both arithmetic and loop tests pass |
| Audit the Prover record | Two bytes `ac 02`, 37 steps and 51 rows |
| [Use both projects](https://baifai.dev/prover/#together) | 15 region proofs, 783,483 replayed rows and 1,230 guest bytes for `core` |

The combined example checks the maintained compiler. Its row count differs from the archived compiler’s `core` example in [the reproduction guide](../docs/REPRODUCE.md). Check the [published seven-build results](https://github.com/tommac/baifai/blob/753d85baa45fb0afd814c84032423709bc8de1d4/verification/results.json) separately from Prover’s thirteen historical and maintained builds. Do not add the two sets of rows together. The Lean argument assumes shared operation semantics for the extracted code. The [pass guide](https://github.com/tommac/baifai/tree/753d85baa45fb0afd814c84032423709bc8de1d4/verification) details what remains trusted.

**Evolution proposal.** The combined check needs an explicit `BAIFAI_PROVER` path because the GitHub ZIP and a Git clone use different folder names. Add a BAIFAI command that reports the required companion revision, compatible compiler digest and missing tools before a long rebuild. Test it with both layouts, a mismatched compiler and a missing Lean toolchain. This is a proposal for the language project. No change to its evolution records or signed population is part of this release.

## Integrate on every full website release

The BAIFAI website generator replaces its entire output directory. **Apply this step after building the base site and before publishing a replacement release.** A base-only deployment would remove the Prover routes. The following commands run from this repository, require Python 3.9+ and expect the site builder to have produced a clean base. Use fresh paths on each run.

```sh
BASE=../baifai/target/website
python3 -B website/build.py "$BASE" --out output/prover-overlay
mkdir -p output/site-preview
cp -R "$BASE/." output/site-preview/
cp -R output/prover-overlay/. output/site-preview/
python3 -m http.server 8738 --bind 127.0.0.1 --directory output/site-preview
```

Open the [local preview](http://127.0.0.1:8738/prover/). The browser checks require Node and Playwright with Chromium available. Run these commands in a separate terminal. Set `CHROMIUM_PATH` if the browser executable lives outside Playwright’s default location.

```sh
python3 -B -m unittest discover -s tests -p test_website.py
node website/test-browser.cjs http://127.0.0.1:8738
```

The browser test tries six viewport widths, both repository and archive links, the three copy controls, calculator boundaries, all 51 raw rows, deep links into both compiler versions, the theme switch, site search and factorial row 105. The test checks the destinations of external links locally. Test the actual ZIPs separately. An optional second argument specifies an existing screenshot directory. For an accurate local preview, serve the same header policy as the production host, including `default-src 'self'`. The production test exercises that policy directly.

## Scope of the files

The builder creates 13 files under `prover/` and updates six discovery files. The changes add a homepage section, documentation index link, verification link, search entries, agent index links and sitemap entries. No new scripts are added to unrelated pages. Only the generated overlay is eligible for this update. Never copy this checkout, the private review ZIP, release tooling or other generated output into a web root.

The online Reader extracts the checked-in book’s style and script as separate same-origin files. Embedded non-executable JSON holds the data, and the browser unpacks it locally. Its five modules include the public copies of the compiler and core examples, the compact teaching example and the guarded division fragment. For the initial release the two compiler sources, seed image and core source and image matched the [public language snapshot](https://github.com/tommac/baifai/tree/363516fb5ff6571f5d364973f8d343dd33948c08) byte for byte. Reconfirm the publication status of inputs before updating the book. A changed source digest must trigger regeneration and review.

Review the [Reader workflow](../docs/ARCHITECTURE.md#reader-internals-and-extension) if the input modules change. The original [offline book](../reader/BAIFAI-Reader.html) remains a single downloadable file for the companion checkout. The online version supports links to a named function with `?module=4&function=bin.uleb128`. Module numbering starts at zero. Invalid selections fall back to the module’s default function.

## Release checks and recovery

1. Compare the base files against the version on the host. Record the existing release target. Abort on any intervening change and rebuild against the newer base. Do not replace another owner’s pending site work.
2. Use the existing BAIFAI static release process and an unused directory. Transfer only public assets, compare the archive digest before extraction, and check the exact file inventory. The new PDF must be served as `application/pdf`. Use regular files with mode 0644 and directories with mode 0755. Check every unaffected file against the previous release.
3. Check the active target again and atomically switch the site symlink to the verified release. No web server, DNS or certificate change is needed. Preserve the previous release for rollback.
4. Run `node website/test-browser.cjs https://baifai.dev`. Compare live HTTPS responses to the expected bytes for the homepage, Prover pages, search, examples, assets, language manifest, downloads and custom 404. Check HTTP and www path and query redirects and neighboring virtual hosts.
5. On failure, retain the evidence. If the faulty release is still active, atomically restore the recorded prior target through the same release procedure. Verify the restored pages before another change.

The initial publication extended a 39-file site to 52 files. The release preserved the story, benchmarks, examples and language documentation. No deployment credential, host identifier or control script is part of the public content.
