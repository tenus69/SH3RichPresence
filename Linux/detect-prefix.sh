#!/usr/bin/env bash

# SH3 Rich Presence - Wine Prefix Detection

set -euo pipefail

usage() {
    echo "Usage: $0 <game-directory> [--prefix <wine-prefix>]" >&2
    exit 1
}

valid_prefix() {
    [[ -d "$1/drive_c" ]] &&
    [[ -f "$1/system.reg" ]] &&
    [[ -f "$1/user.reg" ]]
}

[[ $# -ge 1 ]] || usage

GAME_INPUT="$1"
shift

MANUAL_PREFIX=""

if [[ $# -gt 0 ]]; then
    [[ $# -eq 2 && "$1" == "--prefix" && -n "$2" ]] || usage
    MANUAL_PREFIX="$2"
fi

if ! GAME="$(realpath -e -- "$GAME_INPUT" 2>/dev/null)"; then
    echo "[ERROR] Game directory does not exist." >&2
    exit 1
fi

if [[ ! -f "$GAME/sh3.exe" ]]; then
    echo "[ERROR] sh3.exe not found." >&2
    exit 1
fi

# Manual prefix selection
if [[ -n "$MANUAL_PREFIX" ]]; then
    if ! PREFIX="$(realpath -e -- "$MANUAL_PREFIX" 2>/dev/null)"; then
        echo "[ERROR] Specified Wine prefix does not exist." >&2
        exit 1
    fi

    if ! valid_prefix "$PREFIX"; then
        echo "[ERROR] Invalid Wine prefix: $PREFIX" >&2
        echo "Expected drive_c, system.reg and user.reg." >&2
        exit 1
    fi

    echo "$PREFIX"
    exit 0
fi

# Automatic prefix detection
CURRENT="$GAME"

while [[ "$CURRENT" != "/" ]]; do
    if valid_prefix "$CURRENT"; then
        echo "$CURRENT"
        exit 0
    fi

    CURRENT="$(dirname "$CURRENT")"
done

echo "[ERROR] Wine prefix could not be detected." >&2
echo "The game may be installed outside its prefix." >&2
echo "Specify the Wine prefix using --prefix <wine-prefix>." >&2
exit 1
