#!/bin/bash
set -eu
cd "$(dirname "$0")"
export PATH="${VITASDK:-$PWD/../vitasdk}/bin:$PATH"
python3 modules07.py
cd modules-arm
for name in game player;do
 arm-vita-eabi-ld -r --whole-archive "lib$name.a" --no-whole-archive -o "$name.rel"
 arm-vita-eabi-objcopy --redefine-sym "OpenMerc_Module=OpenMerc_${name}_Module" "$name.rel" "$name.static.o"
done
arm-vita-eabi-ld -r game.static.o player.static.o -o combined.o
arm-vita-eabi-nm -u combined.o >imports.txt
arm-vita-eabi-nm combined.o | grep -E 'GetGameAPI|GetPlayerAPI|GetPlayerApi|GetGameApi|OpenMerc_.*_Module'
arm-vita-eabi-g++ -std=gnu++17 -fsigned-char -DGAME_INCLUDE -I../../src/merc/engine/src/common -I../../src/merc/game/src/script -Wno-invalid-offsetof -O2 ../module-probe.cpp combined.o -Wl,-q,--gc-sections,-T,../vita-gap.ld -lSceKernelModulemgr_stub -lSceLibKernel_stub -lm -o module-probe.elf
vita-elf-create module-probe.elf module-probe.velf
arm-vita-eabi-nm module-probe.elf | grep -E 'GetGameAPI|GetPlayer(Client|Server)API'
