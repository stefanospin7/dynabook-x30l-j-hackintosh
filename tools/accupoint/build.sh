#!/bin/bash
set -euo pipefail

src="$(cd "$(dirname "$0")" && pwd)"
target="${1:-$PWD/Dynabook AccuPoint.app}"
tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT
app="$tmp/Dynabook AccuPoint.app"

if [ -e "$target" ]; then
    printf 'Choose an output path that does not already exist.\n' >&2
    exit 1
fi

mkdir -p "$app/Contents/MacOS"
cp "$src/Info.plist" "$app/Contents/Info.plist"
xcrun clang -O2 -Wall -framework ApplicationServices -framework IOKit \
    "$src/main.c" -o "$app/Contents/MacOS/DynabookAccuPoint"
codesign --force --sign - "$app"
codesign --verify "$app"
mv "$app" "$target"
printf 'Built %s\n' "$target"
