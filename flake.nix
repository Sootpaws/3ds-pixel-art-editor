{
    description = "Pixel art editor for the 3DS";

    inputs = {
        nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";
        toolchain = {
            url = "github:Sootpaws/3ds-toolchain";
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
        buildEnv = toolPkgs: rec {
            DEVKITARM = "${toolPkgs.devkitarm-rules}/devkitARM";
            DEVKITPRO = "${DEVKITARM}/..";
            CTRULIB = "${toolPkgs.libctru}/libctru";
            SPECDIR = "${toolPkgs.devkitarm-crtls}/devkitARM/arm-none-eabi/lib/";
        };
        version = "0.1.0";
        pixel-art-editor = { pkgs, toolPkgs, ... }: pkgs.stdenv.mkDerivation (rec {
            pname = "pixel-art-editor";
            inherit version;

            nativeBuildInputs = [
                toolPkgs._3dstools
            ];

            src = ./.;

            sourceRoot = ".";
            postUnpack = "mv *-source ${pname}; cd ${pname}";

            installPhase = "mkdir $out; cp ${pname}.3dsx $out";
        } // buildEnv toolPkgs);
        sname = "pixel-art-editor";
        pixel-art-editor-native = { pkgs, toolPkgs, ... }: pkgs.stdenv.mkDerivation (rec {
            pname = "pixel-art-editor-native";
            inherit version;

            nativeBuildInputs = [
                toolPkgs.devkitArm
                pkgs.sdl3
            ];

            src = ./.;

            sourceRoot = ".";
            postUnpack = "mv *-source ${sname}; cd ${sname}";

            makeFlags = "NATIVE=1";

            installPhase = "mkdir $out; cp ${pname}.elf $out";
        } // buildEnv toolPkgs);
    in {
        packages = forSystems (input: {
            pixel-art-editor = pixel-art-editor input;
            pixel-art-editor-native = pixel-art-editor-native input;
        });
        devShells = forSystems ({ system, pkgs, toolPkgs, ... }: {
            default = pkgs.mkShell (rec {
                packages = with toolPkgs; [
                    _3dstools
                    _3dslink
                    pkgs.sdl3
                ];
            } // buildEnv toolPkgs);
        });
    };
}
