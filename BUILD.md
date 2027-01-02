# Building SoFVita 0.2.2

Use a POSIX shell with VitaSDK, the VitaSDK graphics dependencies for vitaGL and vitaShaRK (including math-neon, taiHEN and SceShaccCgExt), Python 3, GNU make, FFmpeg and pngquant. The release was built on macOS. Use a fresh checkout, since some build steps reuse existing object files.

Set `VITASDK` to your SDK installation and `SOF_BASE` to the absolute path to the PC game's base folder. Packaging expects the original PAK files there and `SoF.exe` in its parent directory for the LiveArea resources.

```sh
export VITASDK=/path/to/vitasdk
export PATH="$VITASDK/bin:$PATH"
export SOF_BASE="/path/to/Soldier of Fortune/base"
make -C vitaShaRK-master install
make -C vita/vgl17 -j4 NO_DEBUG=1 NO_SPLASHSCREEN=1 install
cd vita
bash build.sh
python3 verify.py
```

The library install targets write to the selected SDK. If you already have matching headers and libraries, you can skip those targets. The build links the local vitaGL archive. The output is `vita/SoF-Vita.vpk`. The release asset is renamed `SoF-Vita-0.2.2.vpk`.

Pre-rendered labels are included. To regenerate them, install Pillow and place Pretendard-SemiBold.otf under `src/merc/data/base/fonts/om/` before running `python3 local16.py` from `vita/`.

## Previous release (0.2.0_Test)


The original 0.2.0_Test build reused three objects compiled without the additional Cortex-A9 tuning and math errno flags. The build script on main now sets those flags per file explicitly. If building the original tag, omit `-mtune=cortex-a9 -fno-math-errno` for `om_tess.c`, `shared/shared.c` and `sof_pmove.c` to match the released ARM code. Package metadata may vary between builds.

The published VPK has SHA-256 `5507cde6292c9072d1a474d60a3f5a050f7de63b4829dcf7b28cc52586e0949f`.
