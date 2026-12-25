#!/bin/sh
# Packs counter.o and colors.o into libtools.a and links a program with it.
set -e
FLAGS="-std=c11 -Wall -Wextra -Wpedantic"
for file in counter colors use_a use_b tools_main; do
    gcc $FLAGS -c "$file.c" -o "$file.o"
done
ar rcs libtools.a counter.o colors.o
gcc $FLAGS tools_main.o use_a.o use_b.o -L. -ltools -o tools_demo
./tools_demo
