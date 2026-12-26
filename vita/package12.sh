#!/bin/bash
set -eu
cd "$(dirname "$0")"
export PATH="${VITASDK:-$PWD/../vitasdk}/bin:$PATH"
bash art12/pack.sh
vita-mksfoex -s TITLE_ID=${SOF_TITLE_ID:-OMRC10013} -s APP_VER=01.89 'Soldier of Fortune' param.sfo
dir=sce_sys/livearea/contents
vita-pack-vpk -s param.sfo -b eboot.bin \
  -a art12/sce_sys/icon0.png=sce_sys/icon0.png \
  -a "art12/$dir/background13.png=$dir/background13.png" \
  -a "art12/$dir/gate13.png=$dir/gate13.png" \
  -a "art12/$dir/template.xml=$dir/template.xml" "${SOF_VPK:-SoF-Vita.vpk}"
