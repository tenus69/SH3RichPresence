#!/usr/bin/env bash

# SH3 Rich Presence - Dependency Installer

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
DEPS="$ROOT/dependencies"

if [[ $# -ne 1 ]]; then
    echo "Usage: $0 <game-directory>"
    exit 1
fi

GAME="$(realpath -e "$1")"

if [[ ! -f "$GAME/sh3.exe" ]]; then
    echo "[ERROR] Invalid Silent Hill 3 directory."
    exit 1
fi

echo "========================================"
echo " SH3 Rich Presence - Dependencies"
echo "========================================"

MISSING=0

for DLL in dinput8.dll discord-rpc.dll; do

    if [[ -f "$GAME/$DLL" ]]; then
        echo "[PASS] Existing $DLL detected."
        echo "[INFO] Preserving existing file."
        continue
    fi

    if [[ ! -f "$DEPS/$DLL" ]]; then
        echo "[ERROR] Required dependency missing: $DLL"
        MISSING=1
        continue
    fi

    install -m 0644 "$DEPS/$DLL" "$GAME/$DLL"

    echo "[SUCCESS] Installed $DLL"

done

if [[ "$MISSING" -ne 0 ]]; then
    echo "[ERROR] Dependency installation incomplete."
    exit 1
fi

echo ""
echo "[SUCCESS] Required DLLs are present."
