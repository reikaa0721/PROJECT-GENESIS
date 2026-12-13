#!/bin/bash
set -eo pipefail
make
python3 score.py
bash cut.sh mid 18 39 1920 30 1 & job=$!
bash cut.sh rise 57 39 1920 30 1
wait $job
bash cut.sh intro 0 18 1920 30 1
bash cut.sh end 96 28 1920 30 1
bash master.sh
