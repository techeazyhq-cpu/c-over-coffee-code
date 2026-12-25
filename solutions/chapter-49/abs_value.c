/* Exercise 27: ABS_VALUE with _Generic.
   Build: gcc -std=c11 -Wall -Wextra -Wpedantic -o abs_value abs_value.c -lm */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define ABS_VALUE(x) _Generic((x), \
    int:   abs,                    \
    long:  labs,                   \
    float: fabsf,                  \
    double: fabs)(x)

int main(void)
{
    const int cold_int = -42;
    const long cold_long = -4000000000L;
    const float cold_float = -2.5f;
    const double cold_double = -0.125;

    printf("int    : %d\n", ABS_VALUE(cold_int));
    printf("long   : %ld\n", ABS_VALUE(cold_long));
    printf("float  : %.3f\n", (double)ABS_VALUE(cold_float));
    printf("double : %.3f\n", ABS_VALUE(cold_double));
    printf("literal: %d %.1f\n", ABS_VALUE(-7), ABS_VALUE(-7.5));
    return 0;
}
