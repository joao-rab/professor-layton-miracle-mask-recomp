#!/bin/sh
# Include the verified compiler in the portable release so Easy Setup works offline.
set -eu
version=0.17.0
target=$1
dest=$2
case "$target" in
    windows) ext=zip; hash=b5663f69581dcf391293fbf16c06cb80d81d806545ce618b4d0bab7f0eb8c428 ;;
    linux) ext=tar.xz; hash=1cbe9df9f27e6b78d14ccbca43b6703a404ef79ef1c463de901d7f088d4e2026 ;;
    *) echo "Unsupported Zig target: $target" >&2; exit 1 ;;
esac
name="zig-x86_64-$target-$version"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
archive="$work/$name.$ext"
curl -fsSL --retry 3 -o "$archive" "https://ziglang.org/download/$version/$name.$ext"
echo "$hash  $archive" | sha256sum -c -
case "$ext" in
    zip) unzip -q "$archive" -d "$work" ;;
    tar.xz) tar -xJf "$archive" -C "$work" ;;
esac
mkdir -p "$(dirname "$dest")"
mv "$work/$name" "$dest"
