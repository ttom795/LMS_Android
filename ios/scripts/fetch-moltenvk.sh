#!/bin/sh
# Downloads MoltenVK and lays it out the way ios/CMakeLists.txt expects:
#   $OUT/lib/libMoltenVK.a
#   $OUT/include/vulkan/*.h
#
# usage: fetch-moltenvk.sh <slice> <outdir> [version]
#   slice: ios-arm64                        (device)
#          ios-arm64_x86_64-simulator       (simulator)
set -eu

SLICE=${1:?slice (ios-arm64 or ios-arm64_x86_64-simulator)}
OUT=${2:?output directory}
VER=${3:-v1.4.2}

WORK=$(mktemp -d)
trap 'rm -rf "$WORK"' EXIT

URL="https://github.com/KhronosGroup/MoltenVK/releases/download/$VER/MoltenVK-all.tar"
echo "fetching $URL"
curl -fsSL -o "$WORK/moltenvk.tar" "$URL"
tar xf "$WORK/moltenvk.tar" -C "$WORK"

LIB="$WORK/MoltenVK/MoltenVK/static/MoltenVK.xcframework/$SLICE/libMoltenVK.a"
if [ ! -f "$LIB" ]; then
    echo "no $SLICE slice in MoltenVK $VER" >&2
    ls "$WORK/MoltenVK/MoltenVK/static/MoltenVK.xcframework" >&2
    exit 1
fi

mkdir -p "$OUT/lib" "$OUT/include"
cp "$LIB" "$OUT/lib/libMoltenVK.a"
cp -R "$WORK/MoltenVK/MoltenVK/include/." "$OUT/include/"
echo "MoltenVK $VER $SLICE -> $OUT ($(wc -c < "$OUT/lib/libMoltenVK.a") bytes)"
