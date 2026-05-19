{

description = "Klein Game Engine Development Environment";

inputs.nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";

outputs =
{ self, nixpkgs }:
let
    system = "x86_64-linux";

    m_cloc = pkgs.writeShellScriptBin "cloc" ''
        fd -e hpp -e cpp . ./ --exclude external | xargs wc -l
    '';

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
        freetype

        # utilities
        m_cloc
    ];
    shellHook = ''
        echo "Welcome to the devShell!"
    '';
    };
};

}
