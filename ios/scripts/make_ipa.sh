#!/bin/sh
# Packages a .app into an unsigned .ipa (Payload/<name>.app).
# The result has no signature: AltStore, Sideloadly or Xcode re-sign it with
# your own Apple ID or developer certificate before installing.
#
# usage: make_ipa.sh <path/to/App.app> <out.ipa>
set -eu

APP=${1:?path to .app}
OUT=${2:?output .ipa}

if [ ! -d "$APP" ]; then
    echo "not a .app bundle: $APP" >&2
    exit 1
fi

WORK=$(mktemp -d)
trap 'rm -rf "$WORK"' EXIT

mkdir -p "$WORK/Payload"
cp -R "$APP" "$WORK/Payload/"

# -y keeps symlinks as symlinks, which iOS requires for embedded frameworks.
( cd "$WORK" && zip -qry "$OUT" Payload )

echo "wrote $OUT ($(wc -c < "$OUT") bytes)"
unzip -l "$OUT" | head -20
