#!/usr/bin/env bash

# SH3 Rich Presence - Linux Uninstaller

set -euo pipefail

echo "========================================"
echo " SH3 Rich Presence - Linux Uninstaller"
echo "========================================"

if [[ $# -gt 0 ]]; then
    GAME="$1"
else
    read -r -p "Enter your SH3 game directory: " GAME
fi

if [[ ! -f "$GAME/sh3.exe" ]]; then
    echo "[ERROR] Invalid SH3 game directory."
    exit 1
fi

GAME="$(realpath "$GAME")"
ASI="$GAME/scripts/SH3RichPresence.asi"

echo "[INFO] Game directory: $GAME"
echo ""
echo "This will disable the SH3 Rich Presence ASI."
echo "Existing backups and shared dependencies will be preserved."

read -r -p "Continue? [y/N]: " CONFIRM

if [[ ! "$CONFIRM" =~ ^[Yy]$ ]]; then
    echo "[INFO] Cancelled."
    exit 0
fi

if [[ -f "$ASI" ]]; then
    DISABLED="$ASI.uninstalled-$(date +%Y%m%d-%H%M%S)"
    mv -- "$ASI" "$DISABLED"
    echo "[SUCCESS] Rich Presence ASI disabled."
    echo "[INFO] Preserved at: $DISABLED"
else
    echo "[INFO] Active Rich Presence ASI not found."
fi

echo ""
echo "[INFO] Preserving:"
echo " - dinput8.dll"
echo " - discord-rpc.dll"
echo " - RPC bridge"
echo " - Discord socket relay"
echo " - Existing ASI backups"
echo " - Other game modifications"
echo ""
echo "[SUCCESS] Uninstallation complete."
