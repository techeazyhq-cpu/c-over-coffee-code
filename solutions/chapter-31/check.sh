#!/bin/sh
# Usage: ./check.sh program.c [arguments]
# Builds three ways, runs the sanitizer build, then Valgrind.
set -u
source_file=$1
shift

echo "== 1. warnings with -O2"
gcc -O2 -Wall -Wextra -c -o /dev/null "$source_file"

echo "== 2. sanitizers (read only the first report)"
gcc -g -fsanitize=address,undefined -o check_asan "$source_file" || exit 1
./check_asan "$@"

echo "== 3. plain -g build under Valgrind"
gcc -g -o check_plain "$source_file" || exit 1
valgrind --leak-check=full --track-origins=yes ./check_plain "$@"
