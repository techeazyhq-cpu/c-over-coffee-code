#!/bin/sh
# Builds the bank module, the demo program and the static library.
set -e
FLAGS="-std=c11 -Wall -Wextra -Wpedantic"
mkdir -p build lib
gcc $FLAGS -Iinclude -Isrc -c src/bank.c -o build/bank.o
gcc $FLAGS -Iinclude -Isrc -c src/audit.c -o build/audit.o
gcc $FLAGS -Iinclude -c src/interest.c -o build/interest.o
gcc $FLAGS -Iinclude -c src/cents.c -o build/cents.o
gcc $FLAGS -Iinclude -c main.c -o build/main.o
gcc build/main.o build/bank.o build/audit.o build/interest.o build/cents.o \
    -o cafe_bank
ar rcs lib/libbank.a build/bank.o build/audit.o build/interest.o build/cents.o
gcc $FLAGS -Iinclude main.c -Llib -lbank -o cafe_lib
./cafe_bank
