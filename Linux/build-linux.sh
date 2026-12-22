#!/usr/bin/env bash

# SH3 Rich Presence - Linux compatibility build
# Compiles a 32-bit Windows ASI using MinGW-w64.

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SOURCE="$ROOT/ASI"
OUTPUT="$ROOT/build-linux"
CXX="${CXX:-i686-w64-mingw32-g++}"

echo "========================================"
echo " SH3 Rich Presence - Linux Build"
echo "========================================"

if ! command -v "$CXX" >/dev/null 2>&1; then
    echo "[ERROR] MinGW-w64 compiler not found."
    echo "Fedora: sudo dnf install mingw32-gcc-c++"
    exit 1
fi

for FILE in \
    "$SOURCE/dllmain.cpp" \
    "$SOURCE/include/discord_rpc.h" \
    "$SOURCE/lib/discord-rpc.lib"
do
    if [[ ! -f "$FILE" ]]; then
        echo "[ERROR] Missing file: $FILE"
        exit 1
    fi
done

mkdir -p "$OUTPUT"

echo "[INFO] Compiler:"
"$CXX" --version | head -n 1

echo "[INFO] Compiling SH3RichPresence.asi..."

"$CXX" \
    -std=c++17 \
    -shared \
    -O2 \
    -static \
    -static-libgcc \
    -static-libstdc++ \
    -I "$SOURCE/include" \
    "$SOURCE/dllmain.cpp" \
    "$SOURCE/lib/discord-rpc.lib" \
    -o "$OUTPUT/SH3RichPresence.asi"

echo ""
echo "[SUCCESS] Build completed!"
echo ""

ls -lh "$OUTPUT/SH3RichPresence.asi"

echo ""
echo "[INFO] Binary architecture:"
file "$OUTPUT/SH3RichPresence.asi"

echo ""
echo "[INFO] DLL dependencies:"
i686-w64-mingw32-objdump -p \
    "$OUTPUT/SH3RichPresence.asi" | grep "DLL Name"

echo ""
echo "[SUCCESS] Linux-compatible ASI is ready."
echo "Output: $OUTPUT/SH3RichPresence.asi"
