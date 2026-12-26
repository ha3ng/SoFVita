#!/bin/bash
# Compile the original level-zero M32 textures into Vita shell resources.
set -eu
cd "$(dirname "$0")"
dir=sce_sys/livearea/contents
mkdir -p "$dir"
python3 extract.py
encode() {
 ffmpeg -v error -y -i "$1" -vf "$2,format=rgb24" -frames:v 1 raw.png
 pngquant --force --speed 1 --nofs --strip --output "$3" 64 raw.png
}
python3 icon26.py
ffmpeg -v error -y -i original26.ico -filter_complex '[0:v]scale=128:128:flags=neighbor,format=rgba,split[x][y];[x]palettegen=reserve_transparent=1[p];[y][p]paletteuse=dither=none' -frames:v 1 sce_sys/icon0.png
encode end_game_art.png 'crop=512:404:0:0,scale=840:500:flags=lanczos' "$dir/background13.png"
encode logo_sof.png 'alphaextract,crop=256:74:0:16,scale=276:80:flags=lanczos,pad=280:158:2:39:black' "$dir/gate13.png"
cp template.xml "$dir/template.xml"
