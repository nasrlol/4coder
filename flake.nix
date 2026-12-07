{
  description = "4coder build environment";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs = { self, nixpkgs }:
    let
      systems = [ "x86_64-linux" "aarch64-linux" ];
      forAllSystems = f: nixpkgs.lib.genAttrs systems (system: f nixpkgs.legacyPackages.${system});
    in {
      # `nix develop`, or `use flake` in .envrc. Everything ./build.sh (custom layer) and
      # ./build_core.sh (4ed + 4ed_app.so) need: g++, X11, Xfixes, GL, freetype, fontconfig.
      devShells = forAllSystems (pkgs: {
        default = pkgs.mkShell {
          packages = with pkgs; [
            gcc
            gdb
            libx11
            libxfixes
            libGL
            freetype
            fontconfig
          ];
        };
      });
    };
}
