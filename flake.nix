{
    description = "Pixel art editor for the 3DS";

    inputs = {
        nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";
        toolchain = {
            url = "/home/sootpaws/Projects/3DS_Homebrew/Packages";
            inputs.nixpkgs.follows = "nixpkgs";
        };
    };

    outputs = { self, nixpkgs, toolchain, ... }: let
        lib = nixpkgs.lib;
        systems = [ "x86_64-linux" ];
        forSystems = f: lib.genAttrs systems
            (system: f rec {
                inherit system lib;
                pkgs = nixpkgs.legacyPackages.${system};
                toolPkgs = toolchain.packages.${system};
            });
        pixel-art-editor = { pkgs, toolPkgs, ... }: pkgs.stdenv.mkDerivation rec {
            pname = "pixel-art-editor";
            version = "0.1.0";

            nativeBuildInputs = [
                toolPkgs._3dstools
            ];

            src = ./.;

            sourceRoot = ".";
            postUnpack = "mv *-source ${pname}; cd ${pname}";

            postPatch = ''
                substituteInPlace Makefile \
                    --replace-warn '3dsx.specs' '${toolPkgs.devkitarm-crtls}/devkitARM/arm-none-eabi/lib/3dsx.specs'
            '';

            installPhase = "mkdir $out; cp ${pname}.3dsx $out";

            DEVKITARM = "${toolPkgs.devkitarm-rules}/devkitARM";
            DEVKITPRO = "${DEVKITARM}/..";
            CTRULIB = "${toolPkgs.libctru}/libctru";
        };
    in {
        packages = forSystems (input: {
            pixel-art-editor = pixel-art-editor input;
        });
        devShells = forSystems ({ system, pkgs, toolPkgs, ... }: rec {
            default = pkgs.mkShell {
                packages = with toolPkgs; [
                    _3dslink
                    _3dstools
                ];

                DEVKITARM = "${toolPkgs.devkitarm-rules}/devkitARM";
                DEVKITPRO = "${DEVKITARM}/..";
                CTRULIB = "${toolPkgs.libctru}/libctru";
            };
        });
    };
}
