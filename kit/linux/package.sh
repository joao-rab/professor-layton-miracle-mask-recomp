#!/bin/sh
# Packs the Linux installer two ways: an AppImage and a tarball.
#
#   package.sh <game program> <3dsrecomp> <version> <output dir>
#
# Both hold the game program (zakuro-game built for Linux), 3dsrecomp, install.sh and the icon. The AppImage starts
# install.sh; the tarball is run with `bash install.sh`. appimagetool and the AppImage runtime are downloaded and
# checked against their SHA-256 (the same versions Zakuro's own AppImage uses).
set -eu

EXE=LaytonMiracleMask
NAME="Professor Layton and the Miracle Mask"
SLUG=layton-miracle-mask-recomp

game=$1
recomp=$2
version=$3
outdir=$4
here=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$outdir"
outdir=$(cd "$outdir" && pwd)
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

tool_url=https://github.com/AppImage/appimagetool/releases/download/1.9.1/appimagetool-x86_64.AppImage
tool_sha256=ed4ce84f0d9caff66f50bcca6ff6f35aae54ce8135408b3fa33abfc3cb384eb0
runtime_url=https://github.com/AppImage/type2-runtime/releases/download/20251108/runtime-x86_64
runtime_sha256=2fca8b443c92510f1483a883f60061ad09b46b978b2631c807cd873a47ec260d

# ---- the tarball: install.sh, bin/, share/
tar_dir="$work/$EXE-$version-linux-x64"
mkdir -p "$tar_dir/bin" "$tar_dir/share"
cp "$game" "$tar_dir/bin/$EXE"
cp "$recomp" "$tar_dir/bin/3dsrecomp"
chmod +x "$tar_dir/bin/$EXE" "$tar_dir/bin/3dsrecomp"
sed "s/^VERSION=.*/VERSION=\"\${VERSION:-$version}\"/" "$here/install.sh" > "$tar_dir/install.sh"
chmod +x "$tar_dir/install.sh"
cp "$here/icon.png" "$tar_dir/share/icon.png"
tar -C "$work" -czf "$outdir/$EXE-$version-linux-x64.tar.gz" "$EXE-$version-linux-x64"
echo "built $outdir/$EXE-$version-linux-x64.tar.gz"

# ---- the AppImage: AppRun runs install.sh, the tools in usr/bin
app="$work/$EXE.AppDir"
mkdir -p "$app/usr/bin" "$app/usr/share/$SLUG"
cp "$tar_dir/bin/$EXE" "$tar_dir/bin/3dsrecomp" "$app/usr/bin/"
cp "$tar_dir/install.sh" "$app/usr/bin/install.sh"
cp "$here/icon.png" "$app/usr/share/$SLUG/icon.png"
cp "$here/icon.png" "$app/$SLUG.png"
cat > "$app/AppRun" <<'EOF'
#!/bin/sh
# the installer, with the tools beside it in the image
here=$(dirname "$(readlink -f "$0")")
export APPDIR="${APPDIR:-$here}"
exec bash "$APPDIR/usr/bin/install.sh" "$@"
EOF
chmod +x "$app/AppRun"
cat > "$app/$SLUG.desktop" <<EOF
[Desktop Entry]
Type=Application
Name=$NAME (installer)
Exec=AppRun
Icon=$SLUG
Terminal=true
Categories=Game;
EOF

if command -v appimagetool >/dev/null 2>&1; then
    tool=$(command -v appimagetool)
else
    curl -fsSL --retry 3 -o "$work/appimagetool" "$tool_url"
    echo "$tool_sha256  $work/appimagetool" | sha256sum -c -
    chmod +x "$work/appimagetool"
    tool="$work/appimagetool"
fi
curl -fsSL --retry 3 -o "$work/runtime" "$runtime_url"
echo "$runtime_sha256  $work/runtime" | sha256sum -c -

image="$outdir/$EXE-$version-linux-x64.AppImage"
APPIMAGE_EXTRACT_AND_RUN=1 ARCH=x86_64 "$tool" --runtime-file "$work/runtime" "$app" "$image"
echo "built $image"
