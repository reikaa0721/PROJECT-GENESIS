#!/bin/bash
set -eo pipefail
# Regenerate both pictures over the finished score.
make
bash cut.sh v1 57 13 960 24 0
bash cut.sh v2 57 13 960 24 1
ffmpeg -v error -y -i build/v1.mp4 -i build/v2.mp4 -filter_complex '[0:v][1:v]hstack[v]' -map '[v]' -map 1:a -c:a copy -c:v libx264 -preset veryfast -threads 2 -crf 17 -movflags faststart site/compare.mp4
ffmpeg -loglevel error -y -ss 8 -i site/compare.mp4 -frames:v 1 -q:v 2 site/compare.jpg
