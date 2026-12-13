#!/bin/bash
set -eo pipefail
# name start seconds width fps revision
mkdir -p build
build/gen "$4" "$2" "$(($3*$5))" "$5" "$6" | ffmpeg -loglevel error -y -f rawvideo -framerate "$5" -pixel_format bgr0 -video_size "${4}x$(($4*9/16))" -i - -ss "$2" -t "$3" -i build/score.wav -c:v libx264 -threads 2 -preset ${SPEED:-veryfast} -crf ${CRF:-17} -pix_fmt yuv420p -c:a aac -b:a 192k -movflags faststart "build/$1.mp4"
