# SH3 Rich Presence — Linux Compatibility

Silent Hill 3 Discord Rich Presence supports Linux through
Wine and Proton using a MinGW-w64 compiled ASI plugin and
a Wine-to-Linux Discord RPC bridge.

## Features

- Real-time location detection
- Health status detection (Fine, Caution and Danger)
- Equipped weapon detection
- Three-address weapon consensus system
- Persistent session timer
- Fog transition detection
- Native Linux Discord Rich Presence
- Guided Linux installation
- Automatic and manual Wine prefix selection
- Support for game directories outside the Wine prefix
- Safe ASI backups and uninstallation

## Tested Configuration

- Fedora KDE
- Heroic Games Launcher (Flatpak)
- GE-Proton9-27
- Native Linux Discord
- RPC Bridge v1.4.1.4
- Ultimate ASI Loader (32-bit)
- Discord RPC v3.4.0 (32-bit)
- Socat and systemd user services
- Steam006 Silent Hill 3 PC Fix

Installation and gameplay have been verified using both
an existing installation and a freshly initialized Wine prefix.

## Requirements

- An existing Silent Hill 3 PC installation
- Wine or Proton
- Discord desktop application
- RPC Bridge
- Bash
- Socat and systemd for the tested Heroic Flatpak configuration

The precompiled Linux release includes:

- SH3RichPresence.asi
- dinput8.dll
- discord-rpc.dll
- Linux installation scripts
- Third-party license files

A compiler is not required when using the precompiled release.

Silent Hill 3 game files are not included.

## Installation

Close Silent Hill 3 before installing.

Download and extract the Linux release archive.

For Fedora users running Heroic Flatpak with native Discord,
install Socat if it is not already available:

```bash
sudo dnf install socat
```

Open a terminal inside the extracted release directory.

### Automatic Wine Prefix Detection

If Silent Hill 3 is installed inside its Wine prefix:

```bash
./Linux/setup-linux.sh "/path/to/SILENT HILL 3"
```

The installer will automatically locate the Wine prefix.

### Manual Wine Prefix Selection

If your game is installed outside its Wine prefix,
specify the prefix manually:

```bash
./Linux/setup-linux.sh "/path/to/SILENT HILL 3" \
    --prefix "/path/to/wine-prefix"
```

Select the same Wine prefix configured in your game launcher.

A valid initialized prefix must contain:

- drive_c/
- system.reg
- user.reg

Paths containing spaces must be enclosed in quotation marks.

### Installation Process

The installer will:

1. Detect or validate the selected Wine prefix.
2. Locate the precompiled ASI.
3. Install missing dependencies while preserving existing DLLs.
4. Back up and install the Rich Presence ASI.
5. Detect or prepare the RPC bridge.
6. Configure the optional Discord socket relay.

Existing dependency DLLs are not overwritten.

## RPC Bridge Setup

Download RPC Bridge from:

https://github.com/EnderIce2/rpc-bridge/releases

RPC Bridge v1.4.1.4 was used during compatibility testing.

Extract the downloaded archive.

When prompted by the installer, provide the full path
to the extracted bridge.exe.

The installer will prepare the executable inside the
selected Wine prefix.

For Heroic Games Launcher:

1. Open your Silent Hill 3 game settings.
2. Select the Wine settings section.
3. Click Run EXE on Prefix.
4. Select the bridge.exe path provided by the installer.
5. Click Install in the RPC Bridge window.

After installing the bridge, run the setup command again.

If you used manual prefix selection, include the same
--prefix argument when resuming installation.

## Heroic Flatpak with Native Discord

When prompted:

    Using Heroic Flatpak with native Discord? [y/N]:

Select y if this matches your configuration.

The installer configures a systemd user service that
relays Discord IPC through the Flatpak sandbox.

An existing active relay service will be preserved.

No network port forwarding is required.

Disable Heroic's built-in Discord Rich Presence to prevent
it from overriding the custom Silent Hill 3 activity.

### ASI Loader Configuration

If the ASI loader does not initialize, configure the
following environment variable in your launcher:

    WINEDLLOVERRIDES=dinput8=n,b

If WINEDLLOVERRIDES already contains other DLL overrides,
append dinput8=n,b using a semicolon rather than replacing
your existing configuration.

For example:

    d3d8=n,b;d3d8r=n,b;dinput8=n,b

## Launching Silent Hill 3

1. Start the Discord desktop application.
2. Launch Silent Hill 3 using your configured Wine or Proton runner.
3. Check your Discord profile for the custom game activity.

## Troubleshooting

### Rich Presence Log

The diagnostic log is located in the game directory:

    SH3RichPresence.log

A successful initialization should include:

    SH3RichPresence ASI loaded successfully!
    [Discord IPC] Pipe 0 reachable
    [Discord RPC] Connected successfully as USERNAME

### RPC Bridge Log

The RPC bridge log is located inside the Wine prefix:

    drive_c/windows/logs/bridge.log

### Socket Relay Status

For Heroic Flatpak with native Discord:

```bash
systemctl --user status sh3-discord-relay.service
```

To view recent relay logs:

```bash
journalctl --user -u sh3-discord-relay.service -n 50 --no-pager
```

### Wine Prefix Not Detected

If automatic detection fails, locate the Wine prefix
configured in your launcher and use the --prefix argument.

### Game Launches but Rich Presence Is Missing

- Confirm that Discord is running.
- Confirm that the ASI loader is enabled.
- Verify that the RPC bridge is installed in the correct prefix.
- Check the Rich Presence and RPC bridge logs.
- Disable the launcher's built-in Discord Rich Presence.
- Verify the socket relay if using the tested Flatpak configuration.

## Uninstallation

Close Silent Hill 3 and run:

```bash
./Linux/uninstall-linux.sh "/path/to/SILENT HILL 3"
```

The uninstaller disables the Rich Presence ASI while
preserving backups and shared dependencies.

The RPC bridge and socket relay are intentionally preserved
because they may be used by other games.

## Building from Source

Building from source requires the full GitHub repository.

On Fedora:

```bash
sudo dnf install mingw32-gcc-c++
```

From the repository root:

```bash
./Linux/build-linux.sh
```

The compiled ASI will be available at:

    build-linux/SH3RichPresence.asi

For installation directly from the source repository,
provide the required 32-bit dependency DLLs in the
dependencies directory or install them in the game directory.

## Compatibility Status

Verified:

- Fedora KDE with Heroic Flatpak and GE-Proton9-27
- Native Linux Discord connectivity
- Existing Wine prefix installation
- Fresh Wine prefix installation and gameplay
- Precompiled ASI installation
- Automatic and manual prefix selection
- External game directory installer logic
- Existing relay service detection
- Safe rejection of invalid Wine prefixes

Additional testing is required for:

- Other Linux distributions
- Alternative launchers
- Other Wine and Proton versions
- Flatpak Discord
- Gameplay with externally stored game directories
- Fresh automated socket relay creation

Linux compatibility is not limited to the tested configuration,
but other configurations are not currently guaranteed.

## Credits

- SH3 Rich Presence
- ThirteenAG — Ultimate ASI Loader
- Discord — Discord RPC
- EnderIce2 — RPC Bridge
- Steam006 — Silent Hill 3 PC Fix
- MinGW-w64
- Wine and Proton
- Heroic Games Launcher
- Socat

Third-party license notices are included in the release archive.

Silent Hill 3 and its associated intellectual property
belong to their respective copyright holders.

This is an unofficial community modification and is not
affiliated with or endorsed by Konami.
