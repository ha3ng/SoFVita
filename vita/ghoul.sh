#!/bin/bash
set -eu
cd "$(dirname "$0")"
export PATH="${VITASDK:-$PWD/../vitasdk}/bin:$PATH"
D=../src/merc/engine/src
mkdir -p ghoul
for unit in "$D"/ghoul/*.cpp; do
 echo "$unit"
 arm-vita-eabi-g++ -std=gnu++17 -fsigned-char -ffp-contract=off -fno-strict-aliasing -O2 -I"$D/common" -c "$unit" -o "ghoul/$(basename "$unit" .cpp).o"
done
arm-vita-eabi-gcc -fsigned-char -O2 -c "$D/common/om_tess.c" -o ghoul/om_tess.o
arm-vita-eabi-ar rcs ghoul/libomghoul.a ghoul/*.o
