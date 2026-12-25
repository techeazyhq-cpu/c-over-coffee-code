#!/bin/sh
# Makes bank-1.0/ with only what a user needs: the public headers and the
# library. bank_internal.h and all the .c files stay at home.
set -e
FLAGS="-std=c11 -Wall -Wextra -Wpedantic"
rm -rf build bank-1.0
mkdir -p build bank-1.0/include bank-1.0/lib

for file in bank audit; do
    gcc $FLAGS -Iinclude -Isrc -c "src/$file.c" -o "build/$file.o"
done
for file in interest cents transfer fee compare; do
    gcc $FLAGS -Iinclude -c "src/$file.c" -o "build/$file.o"
done
ar rcs bank-1.0/lib/libbank.a build/*.o
cp include/bank.h include/cents.h bank-1.0/include/
echo "packed:"
find bank-1.0 -type f | sort
