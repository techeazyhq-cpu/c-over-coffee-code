#!/bin/sh
# Like rebuild.sh, but an object is also rebuilt when any header that its
# .c file includes is newer. gcc -MM lists those headers for us.
# Usage: sh rebuild_deps.sh [program_name]  (run it inside the project folder)
set -e
FLAGS="-std=c11 -Wall -Wextra -Wpedantic"
PROGRAM="${1:-cafe_till}"
objects=""
rebuilt=no

needs_rebuild() {
    object="$1"
    source="$2"

    if [ ! -e "$object" ]; then
        return 0
    fi
    # "bill.o: bill.c bill.h log.h" becomes "bill.c bill.h log.h"
    for dependency in $(gcc -MM "$source" | sed 's/^[^:]*://; s/\\//g'); do
        if [ "$dependency" -nt "$object" ]; then
            return 0
        fi
    done
    return 1
}

for source in *.c; do
    object="${source%.c}.o"
    if needs_rebuild "$object" "$source"; then
        echo "compiling $source"
        gcc $FLAGS -c "$source" -o "$object"
        rebuilt=yes
    fi
    objects="$objects $object"
done
if [ "$rebuilt" = yes ] || [ ! -e "$PROGRAM" ]; then
    echo "linking $PROGRAM"
    gcc $objects -o "$PROGRAM"
else
    echo "$PROGRAM is up to date"
fi
