{
  description = "server-client";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs = { self, nixpkgs }:
  { 
    devShells = {
      aarch64-darwin.default = let 
       pkgs = nixpkgs.legacyPackages.aarch64-darwin;
      in pkgs.mkShell {
        buildInputs = with pkgs; [
          clang
          lldb
          gnumake
          bear
          pkg-config
        ];
        shellHook = ''
          echo "Build commands:"
          echo "  nix build .#server"
          echo "  nix build .#client"
        '';
      };
    };

    packages = {
      aarch64-darwin.server = let 
       pkgs = nixpkgs.legacyPackages.aarch64-darwin;
     in pkgs.stdenv.mkDerivation {
       name = "server";
       src = pkgs.lib.cleanSource ./.;
       nativeBuildInputs = with pkgs; [ clang gnumake pkg-config ];
       buildInputs = with pkgs; []; # No dependencies 

       buildPhase = ''
       mkdir -p bin/
        clang -g -Wall -Wextra -Werror server.c -o server
       '';

       installPhase = ''
         mkdir -p $out/bin
         cp server $out/bin/
       '';
     };
      aarch64-darwin.client = let 
       pkgs = nixpkgs.legacyPackages.aarch64-darwin;
     in pkgs.stdenv.mkDerivation {
       name = "client";
       src = pkgs.lib.cleanSource ./.;
       nativeBuildInputs = with pkgs; [ clang gnumake pkg-config ];
       buildInputs = with pkgs; []; # No dependencies 

       buildPhase = ''
       mkdir -p bin/
        clang -g -Wall -Wextra -Werror client.c -o client
       '';

       installPhase = ''
         mkdir -p $out/bin
         cp client $out/bin/
       '';
     };
    };
  };
}
