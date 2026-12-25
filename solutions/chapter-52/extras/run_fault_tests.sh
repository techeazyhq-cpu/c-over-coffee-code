#!/bin/sh
# Runs cafe_ledger once for every allocation, and makes that one fail.
# Usage: sh run_fault_tests.sh   (from the ledger_ext folder, after copying
# fail_alloc.c into it)
gcc -std=c11 -g -O1 -Isrc src/*.c fail_alloc.c -o ledger_fault \
    -Wl,--wrap=malloc,--wrap=calloc,--wrap=realloc || exit 1
n=1
while [ "$n" -le 12 ]; do
    out=$(FAIL_AT=$n valgrind -q --leak-check=full --error-exitcode=99 \
          ./ledger_fault data/menu.txt data/sales.txt 2>&1 >/dev/null | grep -v "skipped:" | head -3 | tr '\n' ' ')
    FAIL_AT=$n valgrind -q --leak-check=full --error-exitcode=99 \
          ./ledger_fault data/menu.txt data/sales.txt >/dev/null 2>&1
    echo "allocation $n fails: exit $?  ${out}"
    n=$((n + 1))
done
rm -f ledger_fault
