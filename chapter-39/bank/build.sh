#!/bin/sh
# Builds the bank library and the demo program, then packs the library.
set -e
FLAGS="-std=c11 -Wall -Wextra -Wpedantic"
mkdir -p build lib
gcc $FLAGS -Iinclude -Isrc -c src/bank.c -o build/bank.o
gcc $FLAGS -Iinclude -Isrc -c src/audit.c -o build/audit.o
gcc $FLAGS -Iinclude -c src/interest.c -o build/interest.o
gcc $FLAGS -Iinclude -c src/cents.c -o build/cents.o
ar rcs lib/libbank.a build/bank.o build/audit.o build/interest.o build/cents.o
gcc $FLAGS -Iinclude main.c -Llib -lbank -o cafe_bank
./cafe_bank
