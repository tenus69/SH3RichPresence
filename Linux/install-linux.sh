#!/usr/bin/env bash

# SH3 Rich Presence - Linux Installer
# Stage 1: Install the Linux-compatible ASI.

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ASI="$ROOT/build-linux/SH3RichPresence.asi"

echo "========================================"
echo " SH3 Rich Presence - Linux Installer"
echo "========================================"

if [[ ! -f "$ASI" ]]; then
    echo "[ERROR] Linux ASI build not found."
    echo "Run ./Linux/build-linux.sh first."
    exit 1
fi

if [[ $# -gt 0 ]]; then
    GAME="$1"
else
    read -r -p "Enter your Silent Hill 3 game directory: " GAME
fi

if [[ ! -d "$GAME" ]]; then
    echo "[ERROR] Game directory does not exist."
    exit 1
fi

if [[ ! -f "$GAME/sh3.exe" ]]; then
    echo "[ERROR] sh3.exe not found."
    exit 1
fi

GAME="$(realpath "$GAME")"
DEST="$GAME/scripts/SH3RichPresence.asi"

echo "[INFO] Game directory: $GAME"

mkdir -p "$GAME/scripts"

if [[ -f "$DEST" ]]; then
    BACKUP="$DEST.backup-$(date +%Y%m%d-%H%M%S)"
    cp -p -- "$DEST" "$BACKUP"
    echo "[INFO] Existing ASI backed up:"
    echo "$BACKUP"
fi

install -m 0644 "$ASI" "$DEST"

echo "[SUCCESS] Linux-compatible ASI installed."

for DLL in dinput8.dll discord-rpc.dll; do
    if [[ -f "$GAME/$DLL" ]]; then
        echo "[PASS] $DLL found."
    else
        echo "[WARNING] $DLL is missing."
    fi
done

echo ""
echo "Installation directory:"
echo "$GAME"
echo ""
echo "ASI installation complete."
echo "RPC bridge and relay setup are separate."
