# Simply MinUI – Installation Guide

Simply MinUI is designed for the Anbernic RG SP running BaseOS 1.7.2.

## Requirements

- Anbernic RG SP.
- Two microSD cards.
- BaseOS 1.7.2.
- Simply MinUI TF2 installation package.
- Your own ROMs and any required BIOS files.

## 1. Prepare TF1

Download and install the RG SP version of [BaseOS 1.7.2](https://github.com/pvaibhav/BaseOS/releases/tag/v1.7.2).

If you already have BaseOS 1.7.2 installed, you can continue using your existing TF1 card.

## 2. Prepare TF2

1. Download the Simply MinUI TF2 ZIP from [GitHub Releases](https://github.com/SimplyTui/simply-minui/releases) once available.
2. Extract the ZIP contents directly to the root of your formatted TF2 microSD card.
3. Ensure all files and folders are included, including the hidden `.system` folder.
4. Add your games to the appropriate folders within `Roms`.
5. Add any required BIOS files to the `Bios` folder.
6. Safely eject the microSD card.

If you are copying extracted files manually on a Mac, press Command + Shift + Period in Finder to reveal hidden files.

## 3. Start Simply MinUI

1. Ensure your RG SP is powered off.
2. Insert both microSD cards.
3. Power on your device.

Simply MinUI will launch automatically.

To confirm your installation, open System > About.

## 4. Optional boot logo

Simply MinUI includes an optional replacement for the BaseOS boot logo.

Follow the instructions in `Boot Logo/README.txt` to install it.

Back up your original boot logo before replacing it. This step is entirely optional and is not required to run Simply MinUI.

## Updating and returning to your previous installation

A fresh TF2 installation is recommended.

If you are moving from another frontend or an earlier installation, use a spare microSD card and retain your existing card as a backup.

Upgrade migration and rollback have not yet been verified. Incremental updates are not currently supported.

## Support

- [Supported configurations](COMPATIBILITY.md)
- [Release notes](RELEASE-v1.0.0.md)
- [Report an issue](https://github.com/SimplyTui/simply-minui/issues)

## Release availability

The Simply MinUI TF2 installation package is awaiting public release.
