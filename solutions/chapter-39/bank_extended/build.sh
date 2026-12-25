#!/bin/sh
# Builds the bank library and the demo program, then packs the library.
# Only bank.c and audit.c may see the private header (-Isrc).
set -e
FLAGS="${EXTRA_FLAGS:-} -std=c11 -Wall -Wextra -Wpedantic"
mkdir -p build lib
for file in bank audit; do
    gcc $FLAGS -Iinclude -Isrc -c "src/$file.c" -o "build/$file.o"
done
for file in interest cents transfer fee compare; do
    gcc $FLAGS -Iinclude -c "src/$file.c" -o "build/$file.o"
done
ar rcs lib/libbank.a build/bank.o build/audit.o build/interest.o \
    build/cents.o build/transfer.o build/fee.o build/compare.o
gcc $FLAGS -Iinclude main.c ${EXTRA_LINK:+$EXTRA_LINK} -Llib -lbank -o cafe_bank
gcc $FLAGS -Iinclude test_bank.c ${EXTRA_LINK:+$EXTRA_LINK} -Llib -lbank -o test_bank
gcc $FLAGS -Iinclude test_extended.c ${EXTRA_LINK:+$EXTRA_LINK} -Llib -lbank -o test_extended
./test_bank
./test_extended
./cafe_bank
