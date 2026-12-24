#!/bin/sh
# Make a file with MAX nested "depth" times and count the bytes
# that the preprocessor produces.
for depth in 2 4 8 12 16 20; do
    expr="v"
    i=1
    while [ "$i" -le "$depth" ]; do
        expr="MAX(v$i, $expr)"
        i=$((i + 1))
    done
    {
        echo '#define MAX(a, b) (((a) > (b)) ? (a) : (b))'
        echo "int result = $expr;"
    } > /tmp/nest_try.c
    bytes=$(gcc -E -P /tmp/nest_try.c | wc -c)
    echo "depth $depth: $bytes bytes"
done
