# Silent Hill 3 Discord Rich Presence

![Windows](https://img.shields.io/badge/Windows-v1.0.0-blue)
![Linux](https://img.shields.io/badge/Linux-v1.1.0-orange)
![Status](https://img.shields.io/badge/Status-Out%20of%20Beta-brightgreen)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-blue)
![Plugin](https://img.shields.io/badge/Plugin-ASI-orange)

<img width="951" height="705" alt="Mod Promo" src="https://github.com/user-attachments/assets/5f83a45c-6816-4fe4-9e60-f220deb510bb" />

## v1.1.0 – Linux Compatibility Update

Silent Hill 3 Discord Rich Presence is a native ASI plugin
that brings real-time gameplay information directly to your
Discord profile.

After extensive development and testing, the project is
officially out of beta with a completely redesigned weapon
detection system, improved reliability, and expanded
diagnostic logging.

### Now available on Linux!

Version 1.1.0 introduces Linux compatibility through Wine
and Proton, including support for native Linux Discord.

- Precompiled Linux-compatible ASI plugin
- Guided installation scripts
- Automatic and manual Wine prefix detection
- Discord IPC bridge support
- Optional persistent Discord socket relay
- Safe installation backups and uninstallation

The stable Windows v1.0.0 release remains unchanged.

## Screenshots

### Gameplay Showcase

<p align="center">
  <img src="docs/Mod%20Promo2.png" width="100%">
</p>

<p align="center">
  <img src="docs/Promo%203.jpg" width="49%">
  <img src="docs/Promo%204.jpg" width="49%">
</p>

### Dynamic Weapon Detection

The redesigned weapon detection system automatically
displays Heather's currently equipped weapon in Discord.

<p align="center">
  <img src="docs/Promo%205%20weapon%20detection.jpg" width="49%">
  <img src="docs/Promo%206%20weapon%20detection.jpg" width="49%">
</p>

<p align="center">
  <img src="docs/Weaponpromo1.png" width="49%">
  <img src="docs/Weaponpromo2.png" width="49%">
</p>

### Real-Time Health Indicators

Heather's health condition dynamically updates throughout
gameplay.

| Fine | Caution | Danger |
| :---: | :---: | :---: |
| ![Fine](docs/health_fine.png) | ![Caution](docs/health_caution.png) | ![Danger](docs/health_danger.png) |



## Features

- Real-time location tracking
- Live health percentage
- Fine, Caution, and Danger health indicators
- Dynamic equipped weapon detection
- Persistent gameplay session timer
- "Passing Through the Fog..." during area transitions
- Automatic hiding of health and weapons during the Main Menu
- Improved custom clothing mod compatibility
- Native ASI integration
- No separate Rich Presence application required on Windows
- Linux compatibility through Wine and Proton

## What's New in v1.0

### Redesigned Weapon Detection

- Completely rebuilt weapon detection system
- Three primary weapon memory addresses
- Two-out-of-three consensus detection
- Safe single-byte memory reading
- Automatic detection retries
- Last-known valid weapon caching
- Improved reliability across previously problematic areas
- Improved compatibility with custom chrpl.arc files
- Support for in-game costume changes
- Support for suppressed Unlimited SMG detection

Previously problematic areas, including Central Square
Shopping Mall and Otherworld Hospital, have been successfully
tested with the redesigned weapon detection system.

### Improved Diagnostic Logging

The diagnostic log now includes:

- Detected weapon names and IDs
- Raw values from all three primary weapon memory addresses
  when the detection result changes
- Failed weapon detection consensus
- Unreadable memory addresses
- Currently displayed weapon status
- Discord IPC connection diagnostics

## Download

| Platform | Version | Download |
| --- | --- | --- |
| Windows | v1.0.0 | [Download Windows](https://github.com/tenus69/SH3RichPresence/releases/tag/v1.0.0) |
| Linux | v1.1.0 | [Linux release](https://github.com/tenus69/SH3RichPresence/releases/tag/v1.1.0) |

Download only the package intended for your operating system.

## Installation

### Windows

1. Download the Windows v1.0.0 release.
2. Extract the ZIP archive.
3. Copy the included DLL files and scripts folder into your
   Silent Hill 3 installation directory, alongside sh3.exe.
4. Start the Discord desktop application.
5. Launch Silent Hill 3.

If you already have a compatible ASI loader installed,
you do not need to replace it.

### Linux

Download and extract the Linux v1.1.0 release.

Follow the [Linux Installation Guide](Linux/README-Linux.md)
for the complete guided setup process.

A precompiled ASI is included. Compilation is not required
when using the release package.

Do not install the Windows ASI on Linux.

## Compatibility

### Windows

- Silent Hill 3 PC
- Steam006 Silent Hill 3 PC Fix
- Discord desktop application
- Tested custom clothing mods
- In-game costume changes

### Linux

Tested configuration:

- Fedora KDE
- Heroic Games Launcher (Flatpak)
- GE-Proton9-27
- Native Linux Discord
- RPC Bridge v1.4.1.4
- Steam006 Silent Hill 3 PC Fix

Other distributions, Wine versions, Proton versions,
and launchers may work but require additional validation.

## Troubleshooting

Linux users should consult the [Linux Installation Guide](Linux/README-Linux.md).

### Windows Troubleshooting

If Discord Rich Presence does not appear:

- Start Discord before launching the game.
- Ensure Discord activity sharing is enabled.
- Verify that all required DLL files are installed.
- Avoid running multiple Discord clients simultaneously.
- Ensure both applications have matching privilege levels.
- Check the generated diagnostic log.

Running both Discord and Silent Hill 3 as administrator
has successfully resolved connection issues during previous
testing. Try this if running both applications normally
does not work.

## Development Status

**Windows v1.0.0 is officially out of beta.**

**Linux v1.1.0 introduces initial Linux compatibility.**

Fresh automated relay creation and gameplay with external
game directories require additional runtime validation.

The weapon detection system is fully implemented. However,
not every gameplay area, weapon variant, or custom character
mod has been individually verified.

Full-game validation remains a work in progress.

Further testing, compatibility improvements, and location
refinements will continue in future updates.

## Reporting Issues

Please include the following when reporting an issue:

- Current in-game location
- Equipped weapon
- Installed character or clothing mods
- Game executable or PC fix version
- Diagnostic log file (remove personal information)

[Report an issue](https://github.com/tenus69/SH3RichPresence/issues)

## Credits

Developed by **tenus69**.

Special thanks to everyone who tested, supported, and
provided feedback throughout beta development.

## Disclaimer

This is an unofficial fan-made modification and is not
affiliated with Konami or Discord.

**Enjoy your journey through the fog.**
