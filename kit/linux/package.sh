#!/bin/sh
# Packs the Linux installer two ways: an AppImage and a tarball.
#
#   package.sh <game program> <version> <output dir>
# The AppImage and tarball carry the same portable folder and launcher manifest.
set -eu

EXE=LaytonMiracleMask
NAME="Professor Layton and the Miracle Mask"
SLUG=layton-miracle-mask-recomp

game=$1
version=$2
outdir=$3
here=$(cd "$(dirname "$0")" && pwd)
repo=$(cd "$here/../.." && pwd)
mkdir -p "$outdir"
outdir=$(cd "$outdir" && pwd)
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

tool_url=https://github.com/AppImage/appimagetool/releases/download/1.9.1/appimagetool-x86_64.AppImage
tool_sha256=ed4ce84f0d9caff66f50bcca6ff6f35aae54ce8135408b3fa33abfc3cb384eb0
runtime_url=https://github.com/AppImage/type2-runtime/releases/download/20251108/runtime-x86_64
runtime_sha256=2fca8b443c92510f1483a883f60061ad09b46b978b2631c807cd873a47ec260d

# Stage the same portable tree for both formats.
app="$work/$EXE-$version-linux-x64"
mkdir -p "$app/usr/bin"
cp "$game" "$app/usr/bin/$EXE"
chmod +x "$app/usr/bin/$EXE"
cp "$here/icon.png" "$app/$SLUG.png"
cp "$repo/recomplauncher.json" "$repo/README.md" "$repo/LICENSE" "$app/"
cp "$repo/files/Zakuro-LICENSE.txt" "$app/"
sh "$repo/kit/package-zig.sh" linux "$app/usr/bin/tools/zig"
cat > "$app/AppRun" <<'EOF'
#!/bin/sh
here=$(dirname "$(readlink -f "$0")")
# AppImages can be mounted read-only. The launcher supplies its own data directory.
export RECOMPLAUNCHER_DATA="${RECOMPLAUNCHER_DATA:-${XDG_DATA_HOME:-$HOME/.local/share}/layton-miracle-mask-recomp}"
exec "$here/usr/bin/LaytonMiracleMask" "$@"
EOF
chmod +x "$app/AppRun"
cat > "$app/$SLUG.desktop" <<EOF
[Desktop Entry]
Type=Application
Name=$NAME
Exec=AppRun
Icon=$SLUG
Terminal=true
Categories=Game;
EOF

tar -C "$work" -czf "$outdir/$EXE-$version-linux-x64.tar.gz" "$(basename "$app")"
echo "built $outdir/$EXE-$version-linux-x64.tar.gz"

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
