#!/usr/bin/env bash

# SH3 Rich Presence - Discord Socket Relay Setup
# For Heroic Flatpak with native Discord.

set -euo pipefail

SERVICE="sh3-discord-relay.service"
SERVICE_DIR="$HOME/.config/systemd/user"
SERVICE_FILE="$SERVICE_DIR/$SERVICE"
RUNTIME="${XDG_RUNTIME_DIR:?XDG_RUNTIME_DIR is not set}"
SOCKET="$RUNTIME/discord-ipc-0"
RELAY="$RUNTIME/app/com.discordapp.Discord/discord-ipc-0"

echo "========================================"
echo " SH3 Rich Presence - Socket Relay Setup"
echo "========================================"

if ! command -v socat >/dev/null 2>&1; then
    echo "[ERROR] Socat is not installed."
    echo "Fedora: sudo dnf install socat"
    echo "Ubuntu: sudo apt install socat"
    echo "Arch: sudo pacman -S socat"
    exit 1
fi

echo "[PASS] Socat is installed."

if systemctl --user is-active --quiet "$SERVICE"; then
    echo "[PASS] Existing relay service is running."
    echo "[INFO] Skipping installation."
    exit 0
fi

if [[ -e "$SERVICE_FILE" ]]; then
    echo "[INFO] Existing service configuration found."
    echo "[INFO] Review and start the existing service."
    exit 1
fi

if [[ ! -S "$SOCKET" ]]; then
    echo "[ERROR] Native Discord socket not found."
    echo "Start native Discord and try again."
    exit 1
fi

echo "[PASS] Native Discord socket detected."

if [[ -e "$RELAY" || -L "$RELAY" ]]; then
    echo "[ERROR] Relay socket path already exists."
    echo "[INFO] Existing socket left untouched."
    exit 1
fi

mkdir -p "$SERVICE_DIR"

SOCAT="$(command -v socat)"

cat > "$SERVICE_FILE" <<EOF
[Unit]
Description=SH3 Discord RPC Socket Relay

[Service]
Type=simple
ExecStartPre=/usr/bin/mkdir -p %t/app/com.discordapp.Discord
ExecStart=$SOCAT UNIX-LISTEN:%t/app/com.discordapp.Discord/discord-ipc-0,fork,mode=0600 UNIX-CONNECT:%t/discord-ipc-0
Restart=on-failure
RestartSec=5

[Install]
WantedBy=default.target
EOF

systemctl --user daemon-reload
systemctl --user enable --now "$SERVICE"

sleep 2

if systemctl --user is-active --quiet "$SERVICE"; then
    echo "[SUCCESS] Discord relay service is running."
    echo "[SUCCESS] Automatic startup enabled."
else
    echo "[ERROR] Relay service failed to start."
    systemctl --user status "$SERVICE" --no-pager
    exit 1
fi
