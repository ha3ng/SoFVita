#!/bin/bash
set -eu
cd "$(dirname "$0")"
export PATH="${VITASDK:-$PWD/../vitasdk}/bin:$PATH"
G=../src/merc/engine/src/ghoul
mkdir -p model
for unit in weapons.cpp ../src/merc/player/src/pm_tables.cpp model.cpp "$G"/{ghoul_tables,ghb_file,ghoul_codec,ghoul_common}.cpp; do
 obj=model/$(basename "$unit" .cpp).o
 if [[ "$obj" -nt "$unit" ]]; then continue; fi
 if [[ "ghoul/$(basename "$obj")" -nt "$unit" ]]; then cp "ghoul/$(basename "$obj")" "$obj";continue;fi
 arm-vita-eabi-g++ -std=gnu++17 -Wno-invalid-offsetof -fsigned-char -ffp-contract=off -fno-strict-aliasing -O2 -I"$G" -c "$unit" -o "$obj"
done
