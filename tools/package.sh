#!/usr/bin/env bash
# package.sh <version> [generated dir]
# Cross-compiles for Windows and makes dist/T2Recomp-v<version>-Windows-x64.zip.
# With a generated dir (output of t2recomp) the result contains translated game code: name says "private", do not share.
set -euo pipefail
cd "$(dirname "$0")/.."; V=${1:-dev}; GEN=${2:-}; SDLV=3.4.8; T=third_party/_sdl
[ -d $T/SDL3-$SDLV ] || { mkdir -p $T; curl -sSL -o $T/sdl.zip https://github.com/libsdl-org/SDL/releases/download/release-$SDLV/SDL3-devel-$SDLV-mingw.zip; (cd $T && echo "cae58ec9ed12070a26993d76e5fc30def9398e246fba70163cb5ed32e847b013  sdl.zip" | sha256sum -c - && unzip -q sdl.zip); }
S=$PWD/$T/SDL3-$SDLV/x86_64-w64-mingw32; B=build-${GEN:+private-}win; [ -n "$GEN" ] && GEN=$(realpath "$GEN")
cmake -S . -B $B -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake-mingw.cmake -DSDL3_DIR=$S/lib/cmake/SDL3 -DT2_GENERATED_DIR="$GEN" -DCMAKE_BUILD_TYPE=Release
cmake --build $B
N=T2Recomp-v$V-Windows-x64${GEN:+-private}; D=dist/$N; rm -rf $D $D.zip; mkdir -p $D/hd
cp $B/T2Recomp.exe $S/bin/SDL3.dll LICENSE THIRD_PARTY.md README.md LEESMIJ.md recomplauncher.json third_party/gamecontrollerdb/gamecontrollerdb.txt $D/; cp -r shaders licenses $D/
printf 'Put DDS files here (BC7, BC3, BC1 or RGBA) named <address>_<rowbytes>x<height>.dds.\r\nMake templates with "Export the sprites on screen" (F1, Picture).\r\n\r\nZet hier DDS-bestanden (BC7, BC3, BC1 of RGBA) met de naam <adres>_<rijlengte>x<hoogte>.dds.\r\nMaak sjablonen met "Exporteer sprites in beeld" (F1, Beeld).\r\n' > $D/hd/README.txt
(cd $D && zip -qr ../$N.zip .); ls -la dist/$N.zip   # files at the top of the zip: RecompLauncher looks for recomplauncher.json next to the program
