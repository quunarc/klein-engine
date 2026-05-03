{

description = "Klein Game Engine Development Environment";

inputs.nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";

outputs =
{ self, nixpkgs }:
let
    system = "x86_64-linux";
    pkgs = import nixpkgs { inherit system; };
in
{
    devShells.x86_64-linux.default = pkgs.mkShell {
    buildInputs = with pkgs; [
        # build system
        gcc
        mold-wrapped
        cmake
        clang-tools
        gdb

        # libraries
        libGL
        sdl3
        glm
        spdlog

        # utilities
        cloc
    ];
    shellHook = ''
        echo "Welcome to the devShell!"
    '';
    };
};

}
