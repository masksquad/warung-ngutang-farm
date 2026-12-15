#!/bin/bash
# Assemble chunks + subtitle overlay + audio -> final MP4.
# Expects chunks/chunk-00.mp4 .. chunk-11.mp4 in package root.
set -eu
cd "$(dirname "$0")/.."
: > chunks.txt
for i in $(seq -w 0 11); do echo "file 'chunks/chunk-$i.mp4'" >> chunks.txt; done
ffmpeg -hide_banner -loglevel error -y -f concat -safe 0 -i chunks.txt \
  -c copy frames.mp4
ffmpeg -hide_banner -loglevel error -y \
  -i frames.mp4 -i subs/subtitle-track.mov -i episode-audio.wav \
  -filter_complex "[0:v][1:v]overlay=0:880[v]" \
  -map "[v]" -map 2:a -c:v libx264 -pix_fmt yuv420p -preset medium -crf 18 \
  -r 24 -c:a aac -b:a 160k -movflags +faststart \
  -metadata title="Ngutang di Warung 3 Tahun, Kasih Amplop" \
  warung-ngutang-FINAL.mp4
FRAMES=$(ffprobe -v error -select_streams v:0 -count_frames \
  -show_entries stream=nb_read_frames -of csv=p=0 warung-ngutang-FINAL.mp4 | tr -dc '0-9')
DUR=$(ffprobe -v error -show_entries format=duration -of csv=p=0 warung-ngutang-FINAL.mp4 | tr -dc '0-9.')
echo "final frames=$FRAMES duration=$DUR"
[ "$FRAMES" = "1306" ]
