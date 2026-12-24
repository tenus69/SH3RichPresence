#!/usr/bin/env bash

# SH3 Rich Presence - Main Linux Setup
# Tested with Heroic Flatpak and native Discord.

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SCRIPTS="$ROOT/Linux"

echo "========================================"
echo " SH3 Rich Presence - Linux Setup"
echo "========================================"
echo ""

MANUAL_PREFIX=""

if [[ $# -gt 0 ]]; then
    GAME="$1"
    shift
else
    read -r -p "Enter your SH3 game directory: " GAME
fi

if [[ $# -gt 0 ]]; then
    if [[ $# -ne 2 || "$1" != "--prefix" || -z "$2" ]]; then
        echo "Usage: $0 <game-directory> [--prefix <wine-prefix>]" >&2
        exit 1
    fi

    MANUAL_PREFIX="$2"
fi

if [[ ! -f "$GAME/sh3.exe" ]]; then
    echo "[ERROR] Invalid Silent Hill 3 directory."
    exit 1
fi

GAME="$(realpath "$GAME")"

echo "[INFO] Game directory: $GAME"

echo ""
echo "[1/5] Detecting Wine prefix..."

if [[ -n "$MANUAL_PREFIX" ]]; then
    echo "[INFO] Using manually specified Wine prefix."
    PREFIX="$("$SCRIPTS/detect-prefix.sh" "$GAME" --prefix "$MANUAL_PREFIX")"
else
    PREFIX="$("$SCRIPTS/detect-prefix.sh" "$GAME")"
fi

echo "[PASS] Wine prefix: $PREFIX"

echo ""
echo "[2/5] Checking ASI build..."

if [[ ! -f "$ROOT/build-linux/SH3RichPresence.asi" ]]; then
    "$SCRIPTS/build-linux.sh"
else
    echo "[PASS] Existing ASI build found."
fi

echo ""
echo "[3/5] Installing dependencies and Rich Presence..."

"$SCRIPTS/install-dependencies.sh" "$GAME"

"$SCRIPTS/install-linux.sh" "$GAME"

echo ""
echo "[4/5] Checking RPC bridge..."

if [[ ! -f "$PREFIX/drive_c/windows/bridge.exe" ]]; then
    read -r -p "Enter downloaded bridge.exe path: " BRIDGE
    "$SCRIPTS/setup-bridge.sh" "$GAME" "$BRIDGE" --prefix "$PREFIX"

    echo ""
    echo "[ACTION REQUIRED] Install the bridge through your launcher."
    echo "Then run this setup script again."
    exit 0
else
    "$SCRIPTS/setup-bridge.sh" "$GAME" --prefix "$PREFIX"
fi

echo ""
echo "[5/5] Configuring Discord socket relay..."

read -r -p "Using Heroic Flatpak with native Discord? [y/N]: " RELAY

if [[ "$RELAY" =~ ^[Yy]$ ]]; then
    "$SCRIPTS/setup-relay.sh"
else
    echo "[INFO] Skipping Flatpak socket relay."
fi

echo ""
echo "========================================"
echo " Setup steps completed!"
echo "========================================"
echo ""
echo "Before launching Silent Hill 3:"
echo " - Make sure Discord is running."
echo " - Ensure the ASI loader is enabled."
echo " - Disable Heroic's built-in Rich Presence."
echo ""
echo "Launch SH3 and check your Discord profile."
echo ""
echo "Diagnostic log:"
echo "$GAME/SH3RichPresence.log"
