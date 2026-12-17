#!/usr/bin/env bash
# Linux installer for the native PC kit: the setup's steps for Linux x86-64.
#   1. check the ROM (a decrypted NCSD / NCCH) and find a C compiler
#   2. copy the game program and the ROM into the install folder
#   3. 3dsrecomp build <ROM> <install>/_build/out: the game's code to C, compiled into a shared library
#   4. the library into recompiled/<title id>.so, the 60 FPS cheat into cheats/ (only if missing)
#   5. _build deleted, unless --keep
# Nothing is written outside the install folder, besides this installer's log in ~/.local/state.
# The game's settings live in the per-game variables just below; the rest is the same for every kit.
set -euo pipefail

NAME="Professor Layton and the Miracle Mask"
EXE="LaytonMiracleMask"
TITLE_ID="00040000000A8600"
REGION_NOTE="Europe: the 60 FPS cheat's copy"
CHEAT=$'[60 FPS]\n*citra_enabled\n004258A0 00000101\n'
SLUG="layton-miracle-mask-recomp"
VERSION="${VERSION:-dev}"

# (in the AppImage the tools sit in $APPDIR/usr/bin; in the tarball in bin/ beside this script)
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
if [[ -n "${APPDIR:-}" && -x "$APPDIR/usr/bin/$EXE" ]]; then bin="$APPDIR/usr/bin"; share="$APPDIR/usr/share/$SLUG"
else bin="$here/bin"; share="$here/share"; fi

usage() {
    cat <<EOF
$NAME · native PC kit $VERSION · installer for Linux x86-64

Recompiles your decrypted copy of the game for this PC and installs a folder that runs it.

Usage: ${0##*/} [options]
  --rom FILE      your decrypted copy (.cci, .3ds or .cxi)
  --dest DIR      the install folder (default: ~/Games/$EXE)
  --cc COMPILER   the C compiler (default: \$CC, then cc, gcc, clang, zig on PATH)
  --keep          keep the build files (_build, about 1 GB)
  --check         only check the ROM, the compiler and the tools, then stop
  --yes           don't ask anything (with --rom)
  --help          this text

Without --rom and --dest it asks for them. The log goes to
\${XDG_STATE_HOME:-~/.local/state}/$SLUG/logs/.
EOF
}

rom="" dest="" cc="${CC:-}" keep=0 check=0 yes=0
while [[ $# -gt 0 ]]; do
    case "$1" in
        --rom) rom="${2:-}"; shift 2 ;;
        --dest) dest="${2:-}"; shift 2 ;;
        --cc) cc="${2:-}"; shift 2 ;;
        --keep) keep=1; shift ;;
        --check) check=1; shift ;;
        --yes|-y) yes=1; shift ;;
        --help|-h) usage; exit 0 ;;
        *) echo "Unknown option: $1 (see --help)" >&2; exit 2 ;;
    esac
done

state="${XDG_STATE_HOME:-$HOME/.local/state}/$SLUG/logs"
mkdir -p "$state"
log="$state/install-linux-$(date +%Y%m%d-%H%M%S).log"
say() { printf '%s\n' "$*" | tee -a "$log"; }
fail() { say "ERROR: $*"; say "The log is in $log"; exit 1; }
step() { say ""; say "[$1/5] $2"; }

say "$NAME · native PC kit $VERSION · Linux x86-64"
[[ "$(uname -m)" == x86_64 ]] || fail "this installer is for x86-64 PCs (this one is $(uname -m))"
[[ -x "$bin/$EXE" && -x "$bin/3dsrecomp" ]] || fail "the kit is incomplete: $bin/$EXE and $bin/3dsrecomp are needed"

ask() {   # ask <prompt> <default>: the answer, or the default
    local answer
    if [[ $yes -eq 1 || ! -t 0 ]]; then printf '%s' "$2"; return; fi
    read -r -e -p "$1 [${2}]: " answer </dev/tty || true
    printf '%s' "${answer:-$2}"
}

if [[ -z "$rom" ]]; then
    [[ $yes -eq 1 || ! -t 0 ]] && fail "no game given (--rom FILE)"
    rom="$(ask "Your decrypted copy of the game (.cci / .3ds)" "")"
fi
rom="${rom/#\~/$HOME}"
[[ -f "$rom" ]] || fail "no such file: $rom"
rom="$(cd "$(dirname "$rom")" && pwd)/$(basename "$rom")"

# ---- 1. the ROM: NCSD (.cci/.3ds) or a bare NCCH (.cxi); its first partition's program id, and whether it is decrypted
step 1 "Checking the game and the compiler"
bytes() { od -An -tx1 -v -j "$2" -N "$3" "$1" | tr -d ' \n'; }        # hex of N bytes at an offset
le32() { local h; h="$(bytes "$1" "$2" 4)"; echo $(( 16#${h:6:2}${h:4:2}${h:2:2}${h:0:2} )); }
base=0
if [[ "$(bytes "$rom" 256 4)" == 4e435344 ]]; then           # "NCSD"
    base=$(( $(le32 "$rom" $((0x120))) * 0x200 ))
fi
[[ "$(bytes "$rom" $((base + 0x100)) 4)" == 4e434348 ]] || fail "$rom is not a 3DS game (no NCSD / NCCH header)"
idhex="$(bytes "$rom" $((base + 0x118)) 8)"
id=""; for ((i = 14; i >= 0; i -= 2)); do id+="${idhex:i:2}"; done; id="${id^^}"
flags=$(( 16#$(bytes "$rom" $((base + 0x18F)) 1) ))
if (( (flags & 4) == 0 )); then
    fail "this copy is encrypted. The installer needs a decrypted one (GodMode9's \"Decrypt\", or a tool such as 3dstool)."
fi
if [[ "$id" == "$TITLE_ID" ]]; then say "  title $id ($REGION_NOTE)"
else say "  title $id (not the copy the cheat is for: no cheat for it)"; fi

# ---- the compiler: --cc / $CC, else cc, gcc, clang, zig on PATH
if [[ -z "$cc" ]]; then
    for c in cc gcc clang zig; do if command -v "$c" >/dev/null; then cc="$c"; break; fi; done
fi
[[ -n "$cc" ]] || fail "no C compiler found. Install gcc or clang (Debian/Ubuntu: sudo apt install gcc; Fedora: sudo dnf install gcc; Arch: sudo pacman -S gcc), or give one with --cc."
ccpath="$(command -v "${cc%% *}" || true)"
[[ -n "$ccpath" ]] || fail "compiler not found: $cc"
# (3dsrecomp splits CC at spaces; Zig compiles C as "zig cc")
[[ "$(basename "$ccpath")" == zig && "$cc" != *" cc"* ]] && cc="$cc cc"
say "  compiler: $cc ($ccpath)"

if [[ $check -eq 1 ]]; then say ""; say "Everything needed is here."; exit 0; fi

if [[ -z "$dest" ]]; then dest="$(ask "Install folder" "$HOME/Games/$EXE")"; fi
dest="${dest/#\~/$HOME}"
mkdir -p "$dest" || fail "could not create $dest"
dest="$(cd "$dest" && pwd)"
work="$dest/_build"; out="$work/out"
say "  install folder: $dest"

# ---- 2. the program and the ROM
step 2 "Copying the program and the game"
for sub in game recompiled saves textures cheats states logs data; do mkdir -p "$dest/$sub"; done
cp -f "$bin/$EXE" "$dest/$EXE.new" && mv -f "$dest/$EXE.new" "$dest/$EXE" || fail "could not write $dest/$EXE (is the game open?)"
chmod +x "$dest/$EXE"
name="$(basename "$rom")"
if [[ "$rom" != "$dest/game/$name" ]]; then
    # (one copy of the game in game/: any other ROM there goes)
    find "$dest/game" -maxdepth 1 -type f ! -name "$name" -delete
    say "  $name -> game/"
    cp -f "$rom" "$dest/game/$name" || fail "could not copy the game"
fi

# ---- 3. the recompile, with every place 3dsrecomp and the compiler keep things inside _build
step 3 "Recompiling the game"
mkdir -p "$work/data/3dsrecomp" "$work/cache" "$work/zig-cache" "$out"
# (the hints Zakuro wrote beside the last library, functions it found running the game, help the next build)
[[ -f "$dest/recompiled/$id.hints" ]] && cp -f "$dest/recompiled/$id.hints" "$work/data/3dsrecomp/$id.hints"
status=0
( cd "$work" && env CC="$cc" PATH="$(dirname "$ccpath"):$PATH" XDG_DATA_HOME="$work/data" XDG_CACHE_HOME="$work/cache" \
    ZIG_GLOBAL_CACHE_DIR="$work/zig-cache" "$bin/3dsrecomp" build "$dest/game/$name" "$out" ) 2>&1 | tee -a "$log" || status=$?
[[ $status -eq 0 ]] || fail "3dsrecomp stopped (code $status): see the messages above"

# ---- 4. the library and the cheat
step 4 "Installing the code and the 60 FPS cheat"
lib="$out/$id.so"
[[ -f "$lib" ]] || fail "3dsrecomp made no $lib"
# (a running game keeps the one it loaded)
cp -f "$lib" "$dest/recompiled/$id.so.new" && mv -f "$dest/recompiled/$id.so.new" "$dest/recompiled/$id.so" \
    || fail "could not install the library in $dest/recompiled"
say "  recompiled/$id.so"
if [[ "$id" == "$TITLE_ID" ]]; then
    if [[ ! -f "$dest/cheats/$id.txt" ]]; then
        printf '%s' "$CHEAT" > "$dest/cheats/$id.txt"
        say "  cheats/$id.txt (60 FPS, on: Esc > Cheats turns it off)"
    else say "  cheats/$id.txt kept as it was"; fi
fi
# a launcher for the desktop's menus, pointing at this folder
if [[ -f "$share/icon.png" ]]; then
    cp -f "$share/icon.png" "$dest/icon.png"
    cat > "$dest/$EXE.desktop" <<EOF
[Desktop Entry]
Type=Application
Name=$NAME
Exec="$dest/$EXE"
Path=$dest
Icon=$dest/icon.png
Categories=Game;
EOF
    chmod +x "$dest/$EXE.desktop"
    say "  $EXE.desktop (copy it to ~/.local/share/applications to list the game in your menus)"
fi

# ---- 5.
step 5 "Cleaning up"
if [[ $keep -eq 0 ]]; then rm -rf "$work"; say "  _build removed"; else say "  build files kept in $work"; fi
say ""
say "Installation complete. Play with: \"$dest/$EXE\""
say "The log is in $log"
