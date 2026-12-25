#!/bin/sh
# Compiles a .c file only if it is newer than its .o file, then links.
# It does NOT look at headers: see rebuild_deps.sh for the fix.
# Usage: sh rebuild.sh [program_name]      (run it inside the project folder)
set -e
FLAGS="-std=c11 -Wall -Wextra -Wpedantic"
PROGRAM="${1:-cafe_till}"
objects=""

for source in *.c; do
    object="${source%.c}.o"
    if [ ! -e "$object" ] || [ "$source" -nt "$object" ]; then
        echo "compiling $source"
        gcc $FLAGS -c "$source" -o "$object"
    fi
    objects="$objects $object"
done
echo "linking $PROGRAM"
gcc $objects -o "$PROGRAM"
