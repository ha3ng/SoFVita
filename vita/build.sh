#!/bin/bash
set -eu
cd "$(dirname "$0")"
D=../src/merc/engine/src/common
args=(-std=gnu11 -O3 -ffunction-sections -fdata-sections -fsigned-char -ffp-contract=off -DYQ2OSTYPE='"Vita"' -DYQ2ARCH='"arm"' -I"$D" main.c "$D"/{collision,crc,md4,shared/shared,sof_pmove}.c)
if [[ ${1:-} == host ]]; then
 python3 host08.py
 ./campaign-host "$2" test tsr1
 exit
fi
export PATH="${VITASDK:-$PWD/../vitasdk}/bin:$PATH"
if [[ ../src/merc/game/src/props/prop_train.cpp -nt modules-arm/combined.o || ../src/merc/game/src/ai/ai_actions.cpp -nt modules-arm/combined.o || ../src/merc/player/src/pm_weapons.cpp -nt modules-arm/combined.o || ../src/merc/game/src/bots/bot_think.cpp -nt modules-arm/combined.o || ../src/merc/game/src/bots/bot_main.cpp -nt modules-arm/combined.o || ../src/merc/game/src/p_client.cpp -nt modules-arm/combined.o || ../src/merc/game/src/g_pmodel.cpp -nt modules-arm/combined.o || ../src/merc/game/src/g_strings.cpp -nt modules-arm/combined.o || ../src/merc/game/src/g_main.cpp -nt modules-arm/combined.o || ../src/merc/game/src/roster/rg_special.cpp -nt modules-arm/combined.o || ../src/merc/game/src/props/prop_core.cpp -nt modules-arm/combined.o || ../src/merc/game/src/props/prop_lights.cpp -nt modules-arm/combined.o || ../src/merc/game/src/g_phys.cpp -nt modules-arm/combined.o || ../src/merc/game/src/damage/g3_damage.cpp -nt modules-arm/combined.o || ../src/merc/player/src/pm_viewmodel.cpp -nt modules-arm/combined.o || ../src/merc/game/src/ai/ai_decisions.cpp -nt modules-arm/combined.o || ../src/merc/game/src/ai/ai_script.cpp -nt modules-arm/combined.o || ../src/merc/game/src/damage/g3_gore.cpp -nt modules-arm/combined.o || ../src/merc/game/src/damage/g3_human.cpp -nt modules-arm/combined.o || ../src/merc/game/src/ai/ai_object.cpp -nt modules-arm/combined.o || ../src/merc/game/src/damage/g3_ghoul.cpp -nt modules-arm/combined.o || ../src/merc/game/src/tick039.h -nt modules-arm/combined.o || ../src/merc/game/src/damage/g3_shot.cpp -nt modules-arm/combined.o || ../src/merc/game/src/damage/g3_fx.cpp -nt modules-arm/combined.o || ../src/merc/game/src/g_effects.cpp -nt modules-arm/combined.o || ../src/merc/game/src/p_hud.cpp -nt modules-arm/combined.o || ../src/merc/game/src/g_sofents.cpp -nt modules-arm/combined.o || ../src/merc/game/src/props/prop_generic2.cpp -nt modules-arm/combined.o || ../src/merc/game/src/g_utils.cpp -nt modules-arm/combined.o || ../src/merc/game/src/damage/g3_body.cpp -nt modules-arm/combined.o || ../src/merc/game/src/q_shared.cpp -nt modules-arm/combined.o || ! -f modules-arm/combined.o || ../src/merc/game/src/g_weapon.cpp -nt modules-arm/combined.o || ../src/merc/game/src/effects/fx_emit.cpp -nt modules-arm/combined.o ]]; then bash link-modules.sh; fi
if [[ "$D/../ghoul/ghb_file.cpp" -nt ghoul/libomghoul.a || "$D/../ghoul/ghoul_pose.cpp" -nt ghoul/libomghoul.a || "$D/../ghoul/ghoul_inst.cpp" -nt ghoul/libomghoul.a || "$D/../ghoul/ghoul_codec.cpp" -nt ghoul/libomghoul.a || ! -f ghoul/libomghoul.a ]]; then bash ghoul.sh; fi
mkdir -p arm
for file in main.c campaign.c "$D"/../client/fx/fx_eft.c "$D"/../server/{sv_world,sv_pmove}.c "$D"/om_tess.c "$D"/{collision,crc,md4,shared/shared,sof_pmove}.c; do
 obj=arm/$(basename "$file" .c).o
 if [[ "$file" == main.c || "$file" == campaign.c || ! "$obj" -nt "$file" ]]; then
 # Reproduce the three common objects used in the 0.2.0_Test release.
 tune=(-mtune=cortex-a9 -fno-math-errno)
 case "$obj" in
  arm/om_tess.o|arm/shared.o|arm/sof_pmove.o) tune=() ;;
 esac
 arm-vita-eabi-gcc "${args[@]:0:9}" "${tune[@]}" -DVITA -DCAMPAIGN -c "$file" -o "$obj"
 fi
done
bash model.sh
arm-vita-eabi-g++ -std=gnu++17 -O3 -mtune=cortex-a9 -fno-math-errno -fsigned-char -fno-strict-aliasing -I"$D/../ghoul" -I"$D" -c live.cpp -o arm/live.o
arm-vita-eabi-objcopy --redefine-sym bigendien=game_bigendien --redefine-sym com_token=game_com_token --redefine-sym vec3_origin=om_game_origin modules-arm/combined.o modules-arm/runtime.o
make -C vgl17 -j6 NO_DEBUG=1 NO_SPLASHSCREEN=1
arm-vita-eabi-g++ arm/*.o model/{model,weapons}.o modules-arm/runtime.o ghoul/libomghoul.a -Wl,-q,--gc-sections,-T,vita-gap.ld -o sof.elf vgl17/libvitaGL.a -lvitashark -lSceShaccCgExt -ltaihen_stub -lSceShaccCg_stub -lSceGxm_stub -lSceCommonDialog_stub -lSceAppMgr_stub -lSceAppUtil_stub -lSceKernelDmacMgr_stub -lSceKernelModulemgr_stub -lSceLibKernel_stub -lmathneon -lSceDisplay_stub -lSceCtrl_stub -lSceMotion_stub -lSceTouch_stub -lSceSysmem_stub -lSceAudio_stub -lScePower_stub -lSceRtc_stub -lSceKernelModulemgr_stub -lSceLibKernel_stub -lm
python3 symbols08.py sof.elf
vita-elf-create sof.elf sof.velf
vita-make-fself -s sof.velf eboot.bin
bash package12.sh
