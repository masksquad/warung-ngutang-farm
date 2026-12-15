#!/bin/bash
# Render one frame chunk: render_chunk.sh <start> <count> <out.mp4>
set -eu
START=$1; COUNT=$2; OUT=$3
cd "$(dirname "$0")/../src/144"
g++ -std=c++20 -O3 -fno-math-errno -ffp-contract=fast main.cpp -o render
./render a 720 1280 "$START" "$COUNT" | ffmpeg -hide_banner -loglevel error -y \
  -f rawvideo -pix_fmt rgb24 -s 720x1280 -r 24 -i pipe:0 \
  -an -c:v libx264 -pix_fmt yuv420p -preset veryfast -crf 14 \
  -g 24 -movflags +faststart "$OUT"
FRAMES=$(ffprobe -v error -select_streams v:0 -count_frames \
  -show_entries stream=nb_read_frames -of csv=p=0 "$OUT" | tr -dc '0-9')
echo "chunk start=$START count=$COUNT probed_frames=$FRAMES"
[ "$FRAMES" = "$COUNT" ]
