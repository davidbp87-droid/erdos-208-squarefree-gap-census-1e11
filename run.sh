#!/bin/sh
# Clean-copy test: rebuild from source, rerun 10^9, compare checkpoint row.
set -e
cd "$(dirname "$0")"
gcc -O3 -o census208 census208.c -lm
gcc -O3 -o verify208b verify208b.c -lm
nice -n 10 ./census208 1000000000 > /tmp/census208_1e9.csv
grep -q "^1000000000,607927124,12,221167421,1.845901130510,221167421,12,8,463239474$" /tmp/census208_1e9.csv
nice -n 10 ./verify208b 100000000 | grep -q "count=60792694 maxgap=10"
python3 verify208.py census208_1e11.csv
echo "run.sh PASS"
