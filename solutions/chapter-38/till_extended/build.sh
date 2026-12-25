#!/bin/sh
# Compile every .c file on its own, then link the objects.
set -e
FLAGS="-std=c11 -Wall -Wextra -Wpedantic"
for file in main bill menu money log report receipt; do
    gcc $FLAGS -c "$file.c" -o "$file.o"
done
gcc main.o bill.o menu.o money.o log.o report.o receipt.o -o cafe_till
