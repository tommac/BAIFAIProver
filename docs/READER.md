# BAIFAI Reader

[Open the offline file](../reader/BAIFAI-Reader.html) after downloading it from GitHub. It runs locally in a current browser with JavaScript and gzip decompression support. There is no account, server or network dependency. The [Markdown examples](FACTORIAL.md) also work without scripts.

## A five-minute tour

1. Choose **Everyday arithmetic** and **math.factorial**. The summary tells you that valid inputs are 0 through 20. Read the first two checks to see how the function enforces those limits.
2. Select **Follow a run** and enter row 105. The recursive call has already returned 24. The current function multiplies 5 by 24. Row 106 returns 120 from the body. The result check still has to run before the function can finish.
3. Switch to **Guarded division**. When the divisor is zero, the run uses the third input. In **Line by line**, compare that path with the separate check for the most negative integer divided by −1. Both exceptional paths avoid the dangerous arithmetic.
4. Choose **Compact syntax** and search for `safe_div`. One expression states the same guarded operation. Compare [the compact reading](COMPACT.md) with [the ten-block argument](../formal/SafeDiv.md). This comparison illustrates the lowering. The reader does not prove the compiler implements it.
5. Open **Maintained compiler**. Start at `selfhost.compile_wire_to_bf` and select a callee such as `wire.parse_document`. Search within that module by name, alias, summary or called function. Use **Called by** to move back up the call graph.
6. Open **Archived compiler**, search for `bin.uleb128` and follow its run. Row 9 isolates 44. Row 14 sets the continuation bit, making 172. Row 48 joins the two bytes. Compare all the events with the [pencil calculation](../evidence/Compiler-calculation.pdf).

**English only** hides the source column. **Source** displays the full declaration. **Print** prints the current reading mode for the selected function. For the complete execution evidence use the [paper edition commands](REPRODUCE.md).

## Reading key

| Mark | Meaning |
| --- | --- |
| `$0`, `$1` | First and second arguments. The first item is numbered zero. |
| `%3` | A value saved by an instruction in the active region. Numbering restarts in each region. If source registers use gaps or appear out of order, the Reader shows the register number assigned in the binary beside each affected definition. |
| `^0` | First value received by a block on entry. A jump transfers values simultaneously. |
| `$ret` | The value being checked after the body returns. Compact syntax also accepts `$r`. |
| `B2` | Block number 2 within the current region. Start at B0 and follow the selected exits. |
| `tag1@21` | A tagged value created on row 21. For an optional value, tag 1 carries a value. The alternative meanings depend on the type. |
| `X2@48` | Two bytes defined on row 48. Length and origin identify where to look up the contents. |
| `F` and `C` | A function step and a contract step. Calls inside a contract count as contract work. |
| `[start,end)` | Decimal byte offsets. Include the start and stop immediately before the end. |

## Translate your own file

The static translator is available through Python or the compiled `explain` command. A file ending in `.bfc` is read as compact syntax. A known `.bf` is matched byte for byte to an included wire source. For another binary, supply its wire JSON and `--binary`. A mismatch is an error.

```sh
python3 -B tools/explain.py fixtures/reading.bfc --out output/compact.html
python3 -B tools/explain.py fixtures/core.bf --function math.sum_to
python3 -B tools/explain.py fixtures/core.wire.json --binary fixtures/core.bf --out output/core.json
python3 -B tools/explain.py fixtures/current.bf2.json --function vm.kv_u --out output/alias.md
```

Without an output path, the command writes Markdown to standard output. An output name ending in `.html` or `.json` selects the corresponding format. `--format markdown|html|json` overrides inference. A selected function limits text and JSON. An HTML guide opens on that function and retains its module for navigation. Output files must be new.

### Attach a real execution

```sh
make build
mkdir -p output
P=target/release/baifaiprover
"$P" record fixtures/core.bf --entry math.factorial --arg 5 --out output/five
"$P" explain fixtures/core.wire.json --binary fixtures/core.bf --record output/five --rows 103:112 --out output/five.md
```

This produces [the factorial walkthrough](FACTORIAL.md). The module must describe the exact recorded executable. For a compiler invocation, supply the compiler wire source, not the program it compiled. The command calls `check` on the whole recording before showing the selected inclusive interval. The default is the first 200 events. One request can show up to 5,000 events. The surrounding record remains necessary to establish the incoming state. In HTML choose **Follow a run**.

### What the guide knows

- The wire reader covers all 61 supported instruction spellings and five block exits. It links direct, symbolic, self and recursive calls to functions. JSON files often occupy one physical line, so each logical instruction uses its original array path and binary offset. Open the byte label for the full location. Wire JSON is reformatted, and nested types may be summarized.
- The compiler guide has an entry for each of the 182 maintained declarations and 17 distinct archived versions. Summaries are editorial interpretations keyed by exact node ID, binding and arity. Changed code falls back to a structural description. The operation-by-operation rendering still applies.
- Compact reading covers expression-oriented functions and tests, including arithmetic, guards, conditions, calls, assertions, binding, common collection operations, pipelines and pattern matching. It retains physical line numbers within declarations, omitting comment-only and blank lines. Unsupported expressions such as explicit `cfg` and `hole` forms are flagged. It does not implement the full compact grammar, compile code or establish execution offsets for compact text.
- Tracing uses real recorded values. Some rows refer to earlier compound values instead of expanding their full contents. Neither English text nor a matching byte range proves a path was taken. Static analysis, recorded behavior and formal claims are separate.
- Exported HTML includes the original declarations and any selected recorded data. Treat an export with the same care as its source.
