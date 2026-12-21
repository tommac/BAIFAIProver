# Software and source credits

Tom Maciejewski ([tom@certXiv.org](mailto:tom@certXiv.org)) is the creator and developer of [BAIFAI](https://github.com/tommac/baifai) and [BAIFAIProver](https://github.com/tommac/BAIFAIProver).

The [MIT License](LICENSE) covers the software in both projects, including the Reader and the bundled BAIFAI programs. Earlier grants under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) remain valid. The [BAIFAI paper](https://certxiv.org/abs/certxiv:2612.00132v1) and its figures keep their existing publication terms. Third-party dependencies retain their own licenses. Reading or checking a program does not change its license.

## Origins of the examples

The following files in `fixtures/` reproduce files from the [BAIFAI source tree](https://github.com/tommac/baifai/tree/3891c0e624e04131661b9166a362d34599ce3f9f) byte for byte.

| Prover file | BAIFAI source |
| --- | --- |
| `current.bf2.json` | `compiler/compiler.bf2.json` |
| `seed.bf` and `seed.wire.json` | `examples/selfhost.bf` and `examples/selfhost.wire.json` |
| `showcase.bf` | `examples/total_showcase.bf` |
| `core`, `holes`, `io` and `raytracer` in both `.bf` and `.wire.json` | Files of the same name in `examples/` |

The guarded division example in `safe_div.wire.json` isolates a function from the showcase. The compact example in `reading.bfc` illustrates the same operation. The Reader adds English explanations, reformatted source and recorded examples.
