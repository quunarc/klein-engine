{

description = "Klein Game Engine Development Environment";

inputs.nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";

outputs =
{ self, nixpkgs }:
let
    system = "x86_64-linux";

    # ImGUI
    imguiOverlay = (final: prev: {
        imgui-latest = (prev.imgui.override {
            # Enable the specific bindings for your engine here
            IMGUI_BUILD_SDL3_BINDING = true;
            IMGUI_BUILD_OPENGL3_BINDING = true;
        }).overrideAttrs (oldAttrs: rec {
            version = "1.92.7-docking";
            src = prev.fetchFromGitHub {
                owner = "ocornut";
                repo = "imgui";
                rev = "docking";
                hash = "sha256-TnueJKo6E7v17IrrY89fPXnBFKwdEhT+v897xAVKDQQ=";
            };
        });
    });

    m_cloc = pkgs.writeShellScriptBin "cloc" ''
        fd -e hpp -e cpp . ./ --exclude external | xargs wc -l
    '';

    pkgs = import nixpkgs { inherit system; overlays = [ imguiOverlay ]; };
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
        imgui-latest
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
