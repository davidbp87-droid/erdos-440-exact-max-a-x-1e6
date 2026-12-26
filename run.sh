#!/bin/sh
# Regenerate table.csv, sequences.txt, results.json and run all checks.
set -e
cd "$(dirname "$0")"
gcc -O2 -o solver solver.c -lm
nice -n 10 ./solver > table.csv
cat table.csv
python3 generate.py
python3 verify.py
gcc -O2 -o independent_check independent_check.c
nice -n 10 ./independent_check
nice -n 10 python3 independent.py
