# tree-sitter-faun

Read [README.md](README.md) first.

- **Port the compiler's grammar, never lead it.** A change to `grammar.ebnf` in [faun-lang/faun](https://github.com/faun-lang/faun) comes here too, with a case in `test/corpus` for what it reads and, under `refused`, for what it rejects.
- **Keep the grammar small.** Look for another way before adding a rule, a second entry to `conflicts`, or state to the scanner.
- **Never edit what `just test` generates:** `src/parser.c`, `src/grammar.json`, `src/node-types.json` and `src/tree_sitter`. Commit it with the change to `grammar.js`.
- **Keep the package's layout,** `parser` and `queries/`, and the names the queries capture. [The benchmarks](https://github.com/faun-lang/benchmarks) and [faun-lang.org](https://github.com/faun-lang/faun-lang.org) colour Faun by them.
- **Prefer fewer commands, scripts and files.**
