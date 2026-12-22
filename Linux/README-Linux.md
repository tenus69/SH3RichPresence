# SH3 Rich Presence — Linux Compatibility

Silent Hill 3 Discord Rich Presence supports Linux through
Wine and Proton using a MinGW-w64 compiled ASI plugin.

## Tested configuration

- Fedora KDE
- Heroic Games Launcher (Flatpak)
- GE-Proton9-27
- Native Linux Discord
- RPC Bridge v1.4.1.4
- Socat and systemd user services
- Steam006 Silent Hill 3 PC Fix

## Features

- Live location detection
- Health status detection
- Equipped weapon detection
- Three-address weapon consensus
- Persistent session timer
- Native Linux Discord Rich Presence

## Requirements

- Silent Hill 3 PC
- Wine or Proton
- Compatible ASI loader
- discord-rpc.dll
- Discord desktop application
- MinGW-w64 (for building from source)
- Socat (for the tested Flatpak configuration)

### Fedora build dependencies

    sudo dnf install mingw32-gcc-c++ socat

## Building from source

From the repository root:

    ./Linux/build-linux.sh

The compiled ASI will be available at:

    build-linux/SH3RichPresence.asi

## Installation

Close Silent Hill 3 before installing.

Ensure dinput8.dll and discord-rpc.dll are already
installed in the game directory.

Run:

    ./Linux/setup-linux.sh "/path/to/SILENT HILL 3"

The installer will:

1. Detect the Wine prefix.
2. Locate or compile the Linux-compatible ASI.
3. Back up and install the ASI.
4. Detect or prepare the RPC bridge.
5. Configure the optional Discord socket relay.

## RPC Bridge

Download RPC Bridge from:

https://github.com/EnderIce2/rpc-bridge/releases

If prompted, provide the path to bridge.exe.

Use your launcher's Run EXE on Prefix feature to install
the bridge into the same Wine prefix as Silent Hill 3.

After installation, run the setup script again.

## Heroic Flatpak

If using Heroic Flatpak with native Discord, enable the
Socat relay when prompted.

Disable Heroic's built-in Discord Rich Presence to prevent
it from overriding the custom SH3 activity.

## Troubleshooting

Check the Rich Presence log in the game directory:

    SH3RichPresence.log

Check the socket relay:

    systemctl --user status sh3-discord-relay.service

A successful Discord connection will report:

    [Discord RPC] Connected successfully as USERNAME

## Uninstallation

    ./Linux/uninstall-linux.sh "/path/to/SILENT HILL 3"

This disables the ASI while preserving backups and shared
dependencies.

## Compatibility status

Linux support has been verified on the tested Fedora
and Heroic configuration.

Fresh installations, other distributions and alternative
launchers require additional testing.

## Credits

- SH3 Rich Presence
- Discord RPC
- EnderIce2 RPC Bridge
- MinGW-w64
- Wine and Proton
- Socat
