#!/bin/bash
set -eo pipefail
printf 'file %s.mp4\n' intro mid rise end >build/sequence
ffmpeg -v error -y -f concat -safe 0 -i build/sequence -i build/score.wav -map 0:v -map 1:a -c:v copy -c:a aac -b:a 256k -movflags +faststart build/Sunbearer.mp4
for pair in '6 still1' '51 still2' '101 still3' '66.05 poster'; do
 set -- $pair
 ffmpeg -v error -y -ss "$1" -i build/Sunbearer.mp4 -frames:v 1 -q:v 2 site/$2.jpg
done
ffmpeg -v error -y -i build/Sunbearer.mp4 -c:v libx264 -threads 3 -preset veryfast -crf 21 -maxrate 4900k -bufsize 7200k -c:a copy -movflags +faststart site/film.mp4
