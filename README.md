# tree-sitter-faun

A [tree-sitter](https://tree-sitter.github.io) grammar for [Faun](https://github.com/faun-lang/faun), with queries by which Helix highlights, indents and selects.

## Helix

Copy [`languages.toml`](languages.toml) to `~/.config/helix/`, or its tables into the one already there. Helix then fetches and builds the parser, with git and a C compiler. The queries come with it, but need a link:

```sh
hx --grammar fetch && hx --grammar build
mkdir -p ~/.config/helix/runtime/queries
ln -s ../grammars/sources/faun/queries ~/.config/helix/runtime/queries/faun
```

`hx --health faun` should tick the parser and all three queries. The language server and the formatter are `faun` itself, which must be on the `PATH`. To update, run the first line again. To stay on one version, replace `main` in `languages.toml` with a commit.

With Nix, the flake's package has the parser built. In home-manager, where `tree-sitter-faun` is this flake as an input:

```nix
xdg.configFile = {
  "helix/languages.toml".source = "${tree-sitter-faun}/languages.toml";
  "helix/runtime/grammars/faun.so".source = "${tree-sitter-faun.packages.${system}.default}/parser";
  "helix/runtime/queries/faun".source = "${tree-sitter-faun}/queries";
};
```

Another editor can build the parser from `src/`, but the queries use Helix's scopes, so it would need its own.

## The grammar

[`grammar.js`](grammar.js) ports the compiler's [`grammar.ebnf`](https://github.com/faun-lang/faun/blob/main/src/syntax/src/grammar.ebnf) rule for rule. What the compiler's lexer reads by looking past a token, [`src/scanner.c`](src/scanner.c) reads here: whether a name's `!` makes it an effect's, and that an interpolation contains no string, brace or comment. Lines stay flat, as in the EBNF, so a clause's body is the lines after it rather than a node under it.

The grammar reads every program the compiler reads, and rejects most of what it rejects, but not all: an editor needs a tree, not a verdict. What the compiler rejects after parsing, such as a `_` left in an expression or a binding after a body's result, is read without complaint.

## Changing it

```console
$ nix develop
$ just test             # with Faun checked out in ../faun
$ just faun=PATH test   # or elsewhere
```

This writes the parser in `src/` again, runs the corpus in [`test/corpus`](test/corpus), and parses every program in Faun's repository but those whose syntax it rejects. The parser is committed, so that editors build it without the tree-sitter CLI. CI fails if it is stale, and parses the programs of Faun's newest `main` each night, so a change to the language that is missing here fails by the next morning.
