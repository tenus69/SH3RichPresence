#!/usr/bin/env bash

# SH3 Rich Presence - RPC Bridge Setup

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

if [[ $# -lt 1 ]]; then
    echo "Usage: $0 <game-directory> [bridge-exe]"
    exit 1
fi

GAME="$1"
PREFIX="$("$ROOT/Linux/detect-prefix.sh" "$GAME")"
BRIDGE="$PREFIX/drive_c/windows/bridge.exe"

echo "========================================"
echo " SH3 Rich Presence - RPC Bridge Setup"
echo "========================================"

echo "[INFO] Wine prefix: $PREFIX"

if [[ -f "$BRIDGE" ]]; then
    echo "[PASS] Existing RPC bridge detected."
    echo "[INFO] Location: $BRIDGE"
    echo "[INFO] Skipping installation."
    exit 0
fi

if [[ $# -lt 2 ]]; then
    echo "[INFO] RPC bridge installation required."
    echo "Download the bridge from:"
    echo "https://github.com/EnderIce2/rpc-bridge/releases"
    echo ""
    echo "Run this script again with the bridge.exe path."
    exit 1
fi

BRIDGE_SOURCE="$(realpath -e "$2")"

if [[ ! -f "$BRIDGE_SOURCE" ]]; then
    echo "[ERROR] bridge.exe not found."
    exit 1
fi

STAGING="$PREFIX/drive_c/discord-bridge"

mkdir -p "$STAGING"

install -m 0644 "$BRIDGE_SOURCE" "$STAGING/bridge.exe"

echo "[SUCCESS] RPC bridge prepared."
echo ""
echo "Open your game launcher."
echo "Run the following EXE inside the SH3 prefix:"
echo ""
echo "$STAGING/bridge.exe"
echo ""
echo "Select Install in the bridge window."
echo "Then run this script again to verify installation."
