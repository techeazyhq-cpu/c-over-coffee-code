#!/bin/sh
# Compiles the examples of Chapter 50 as shown in the chapter.
# Needs GCC 13 or newer. Clang 18 is used for a few comparisons.
set -e
W="-std=c11 -Wall -Wextra"
for p in kinds unsequenced overflow_check table_search null_check aliasing float_bits till_report safe_add; do
  gcc $W -O0 -o ${p}_o0 $p.c
  gcc $W -O2 -o ${p}_o2 $p.c
done
gcc $W -O2 -fwrapv -o overflow_check_wrapv overflow_check.c
gcc $W -O2 -fno-strict-aliasing -o aliasing_nsa aliasing.c
gcc $W -g -fsanitize=undefined -o ubsan_tour ubsan_tour.c
gcc $W -g -fsanitize=undefined -fno-sanitize-recover=all -o ubsan_tour_stop ubsan_tour.c
gcc $W -g -fsanitize=undefined -o till_report_ubsan till_report.c
gcc $W -O2 -fsanitize=undefined -o till_report_fixed till_report_fixed.c
gcc -std=c11 -O2 -S -masm=intel -fno-asynchronous-unwind-tables -fno-ident -o asm_peek.s asm_peek.c
echo "all examples built"
