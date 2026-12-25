#!/bin/sh
# Exercise 36: build every .c file of a folder with AddressSanitizer and
# UBSan, run each program, and report. Usage: ./sanitize.sh [folder]
# Exit code: 0 = everything built and ran clean,
#            1 = at least one program failed to build,
#            2 = at least one program ran but a sanitizer (or a crash) stopped it.
# A build failure (1) is a more basic problem than a finding (2), so when
# both happen the script returns 1.
folder=${1:-.}
flags="-std=c11 -Wall -Wextra -g -O1 -fsanitize=address,undefined -fno-sanitize-recover=undefined"
work=$(mktemp -d)
build_failed=0
run_failed=0

for source in "$folder"/*.c; do
    [ -e "$source" ] || continue
    grep -q "main *(" "$source" || continue     # skip files without main
    name=$(basename "$source" .c)
    if ! gcc $flags "$source" -o "$work/$name" 2> "$work/$name.log"; then
        echo "BUILD FAILED  $name"
        build_failed=1
        continue
    fi
    if timeout 10 "$work/$name" < /dev/null > "$work/$name.out" 2> "$work/$name.err"; then
        echo "clean         $name"
    else
        echo "FINDING       $name (exit code $?)"
        run_failed=1
    fi
done

rm -rf "$work"
[ "$build_failed" -eq 1 ] && exit 1
[ "$run_failed" -eq 1 ] && exit 2
exit 0
