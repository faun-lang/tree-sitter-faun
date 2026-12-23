{
  inputs.nixpkgs.url = "github:nixos/nixpkgs/nixos-26.11";

  outputs =
    { nixpkgs, ... }:
    let
      forAllSystems =
        outputs:
        nixpkgs.lib.genAttrs [
          "x86_64-linux"
          "aarch64-linux"
          "aarch64-darwin"
        ] (system: outputs nixpkgs.legacyPackages.${system});
    in
    {
      # The parser as an editor loads it, at `parser`, with `queries/` beside it.
      packages = forAllSystems (pkgs: {
        default = pkgs.tree-sitter.buildGrammar {
          language = "faun";
          version = (pkgs.lib.importJSON ./tree-sitter.json).metadata.version;
          src = ./.;
        };
      });

      devShells = forAllSystems (pkgs: {
        default = pkgs.mkShell {
          packages = with pkgs; [
            fd
            just
            nixfmt
            tree-sitter
          ];
        };
      });
    };
}
