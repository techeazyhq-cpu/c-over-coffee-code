#!/bin/sh
# Compiles the examples of Chapter 49 as shown in the chapter.
# Needs GCC 13 or newer and Clang 18 or newer (a few examples use Clang).
set -e
W="-Wall -Wextra -Wpedantic"
gcc -std=c99 $W -o c99_in_c89 c99_in_c89.c
gcc -std=c99 $W -o bool_values bool_values.c
gcc -std=c11 $W -o designated designated.c
gcc -std=c11 $W -o flexible flexible.c
gcc -std=c11 $W -Wvla -o vla_on_stack vla_on_stack.c
gcc -std=c2x $W -o log_macro_opt log_macro_opt.c
gcc -std=c11 $W -o static_checks static_checks.c
gcc -std=c11 $W -o generic_demo generic_demo.c
gcc -std=c11 $W -o generic_print generic_print.c
gcc -std=c11 $W -o unicode unicode.c
gcc -std=c11 $W -o noreturn_demo noreturn_demo.c
gcc -std=c2x $W -o c23_basics c23_basics.c
gcc -std=c2x $W -o attributes attributes.c
gcc -std=c2x $W -o null_types null_types.c
gcc -std=c2x $W -o enum_type enum_type.c
gcc -std=c2x $W -o bit_tools bit_tools.c
gcc -std=c2x $W -o modern_menu modern_menu.c
gcc -std=c89 -pedantic-errors -Wall -Wextra -o old_menu old_menu.c
gcc -std=c2x $W -o compat_demo compat_demo.c
gcc -std=c17 $W -o empty_parens empty_parens.c
gcc -std=gnu17 -Wall -Wextra -o gnu_only gnu_only.c
gcc -std=c99 -Wall -Wextra -g -fsanitize=address -o loop_variable_outside loop_variable_outside.c
clang -std=c23 $W -o checked_math checked_math.c
clang -std=c23 $W -o bit_int bit_int.c
# These are meant to fail, or to warn:
#   gcc -std=c89 -pedantic-errors c99_in_c89.c      (C99 features in C89)
#   gcc -std=c11 static_checks_failing.c             (static_assert fails)
#   gcc -std=c99 log_macro.c                        (empty __VA_ARGS__ catch)
#   gcc -std=c99 scoped_loop.c                      (loop variable is gone)
#   gcc -std=c2x empty_parens.c                     (error in C23)
