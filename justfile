# The checkout of Faun whose programs the tests parse
faun := "../faun"

# List the recipes
[private]
default:
    @just --list --unsorted

# Regenerate the parser, run the corpus and parse Faun's own programs
test:
    tree-sitter generate --js-runtime native
    tree-sitter test
    fd -e fn -E refused_syntax . {{ faun }} -X tree-sitter parse --quiet --stat

# Format everything
fmt:
    just --fmt
    nixfmt flake.nix

# Check formatting
check:
    just --fmt --check
    nixfmt --check flake.nix
