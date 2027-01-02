# SoFVita

An unofficial native PS Vita port of *Soldier of Fortune* (2000), based on [openMERC](https://github.com/sidreshot/openMERC). Play the single-player campaign or set up a local match with up to seven bots. The port includes remappable controls, gyro aiming, adjustable resolution and Korean localization.

**[Download 0.2.2_Test](https://github.com/ha3ng/SoFVita/releases/tag/0.2.2_Test)**

> [!WARNING]
> This is a test build. Testing on physical PS Vita hardware has been limited, and the full campaign has not been verified from start to finish. You may encounter crashes, progression issues or lost saves. Please back up your data before installing or updating, and use this build at your own risk.

## Installation

You will need a homebrew-enabled PS Vita with VitaShell, the shader compiler module `libshacccg.suprx` and your own PC copy of *Soldier of Fortune*. The VPK does not include the game archives.

1. Check for `libshacccg.suprx` in `ur0:data/` or `ur0:data/external/`. If you already have it, keep your existing copy.
2. Open the PC game's `base` folder and copy its original PAK files to **`ux0:data/sof/base/`** on your Vita. Use lowercase filenames. Copy all the archives present in your edition, including `gs.pak` if available. Do not unpack them.
3. Download **SoF-Vita-0.2.2.vpk** from the [release page](https://github.com/ha3ng/SoFVita/releases/tag/0.2.2_Test). Transfer it to your Vita and install it with VitaShell.
4. Launch **Soldier of Fortune** from LiveArea. The title screen shows **0.2.2**.

New installations start in English. To switch languages, open **Options → Language**. Updates keep your saved preference, including Korean. If you never selected a language in an earlier build, the game will start in English.

The PC installation used for testing has the following files.

```text
ux0:data/sof/base/
├── pak0.pak
├── pak1.pak
├── pak2.pak
├── pak3.pak
└── gs.pak
```

If the game cannot find its data, check that the first archive is at `ux0:data/sof/base/pak0.pak`. If you are updating, back up `ux0:data/sof/` first and install the new VPK over the existing app.

## Reporting issues

Please [open an issue](https://github.com/ha3ng/SoFVita/issues) with the stage, what you were doing, and what happened. If possible, include your Vita model, game edition, graphics settings and a screenshot or `ux0:data/sof/boot.log` from the affected session. Copy the log before restarting the game. Please do not upload game archives.

Local bot matches are supported. Online multiplayer is not available in this build.

## Source and credits

See [BUILD.md](BUILD.md) for build instructions. Thank you to the openMERC team, the Yamagi Quake II and Quake II developers, the VitaSDK community, Rinnegatamante and the contributors to vitaGL and vitaShaRK.

**SoFVita's port code and modifications follow openMERC's GNU General Public License, version 2 or any later version (GPL-2.0-or-later).** See [LICENSE](LICENSE) and [third-party notices](NOTICE.md). This software is provided without warranty.

*Soldier of Fortune*, its artwork, trademarks and game data belong to their respective owners. The code license does not cover these assets. This is an independent fan project.