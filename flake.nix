{
  description = "C/C++ development environment";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs = {
    self,
    nixpkgs,
  }: let
    system = "x86_64-linux";
    pkgs = import nixpkgs {inherit system;};
  in {
    devShells.${system}.default = pkgs.mkShell {
      packages = with pkgs; [
        # Compiler
        clang

        # Build system
        cmake
        ninja

        # Debugging
        gdb

        # Language tooling
        clang-tools

        # Dependency management
        pkg-config
      ];

      shellHook = ''
        echo "C/C++ development environment loaded"
        echo "Compiler: $(clang++ --version | head -n 1)"
        echo "CMake: $(cmake --version | head -n 1)"
      '';
    };
  };
}
