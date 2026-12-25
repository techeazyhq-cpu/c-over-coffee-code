#!/bin/sh
# Every header must compile when it is the only thing in the file.
for header in "$@"; do
    if gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -Isrc \
           -fsyntax-only -x c "$header"; then
        echo "ok:   $header"
    else
        echo "FAIL: $header"
    fi
done
