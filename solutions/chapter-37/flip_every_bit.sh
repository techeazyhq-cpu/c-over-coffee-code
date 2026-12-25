#!/bin/sh
# Flips every single bit of class.dat, one copy at a time, and counts the
# answers of "student_file list". Usage: sh flip_every_bit.sh ./student_file
program=${1:-./student_file}
size=$(wc -c < class.dat)
tried=0
for offset in $(seq 0 $((size - 1))); do
    for bit in 0 1 2 3 4 5 6 7; do
        cp class.dat flipped.dat
        ./bit_flip flipped.dat "$offset" "$bit"
        "$program" list flipped.dat 2>&1 | head -1
        tried=$((tried + 1))
    done
done | sed 's/^[0-9]*: .*/ACCEPTED (list printed a record)/' | sort | uniq -c | sort -rn
