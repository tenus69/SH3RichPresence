#!/usr/bin/env bash

# SH3 Rich Presence - Wine Prefix Detection

set -euo pipefail

if [[ $# -ne 1 ]]; then
    echo "Usage: $0 <game-directory>" >&2
    exit 1
fi

GAME="$(realpath -e "$1")"

if [[ ! -f "$GAME/sh3.exe" ]]; then
    echo "[ERROR] sh3.exe not found." >&2
    exit 1
fi

CURRENT="$GAME"

while [[ "$CURRENT" != "/" ]]; do
    if [[ -d "$CURRENT/drive_c" ]] &&
       [[ -f "$CURRENT/system.reg" ]] &&
       [[ -f "$CURRENT/user.reg" ]]; then

        echo "$CURRENT"
        exit 0
    fi

    CURRENT="$(dirname "$CURRENT")"
done

echo "[ERROR] Wine prefix could not be detected." >&2
echo "The game may be installed outside its prefix." >&2
exit 1
