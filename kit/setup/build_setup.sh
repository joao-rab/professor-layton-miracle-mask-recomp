#!/bin/sh
# Builds LaytonMiracleMask-Setup.exe with mingw-w64 or llvm-mingw (Linux or Windows' MSYS shell).
# The game's program (zakuro-game, LaytonMiracleMask.exe) is put inside the setup, so build it first:
#   GAME_EXE=<path to LaytonMiracleMask.exe> sh build_setup.sh
#   LLVM_MINGW=<llvm-mingw folder> GAME_EXE=... sh build_setup.sh
set -e
cd "$(dirname "$0")"
GAME_EXE="${GAME_EXE:-../../../zakuro/target/x86_64-pc-windows-gnu/release/LaytonMiracleMask.exe}"
[ -f "$GAME_EXE" ] || { echo "LaytonMiracleMask.exe not found: $GAME_EXE (set GAME_EXE)"; exit 1; }
if [ -n "$LLVM_MINGW" ]; then P="$LLVM_MINGW/bin/x86_64-w64-mingw32-"; CC="${P}clang"; else P="x86_64-w64-mingw32-"; CC="${P}gcc"; fi
cp "$GAME_EXE" game.bin
"${P}windres" setup.rc -O coff -o setup.res
"$CC" -O2 -Wall -Wno-unused-parameter -municode -mwindows setup.c setup.res -o ../../LaytonMiracleMask-Setup.exe \
  -lcomctl32 -lcomdlg32 -lshell32 -lole32 -luuid -lbcrypt -static
rm -f setup.res game.bin
echo built LaytonMiracleMask-Setup.exe
