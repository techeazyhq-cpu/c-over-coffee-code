#include <stdio.h>

long twice(const long value);     /* does not match twice.c */

int main(void)
{
    printf("twice(21)         = %ld\n", twice(21L));
    printf("twice(-21)        = %ld\n", twice(-21L));
    printf("twice(3000000000) = %ld\n", twice(3000000000L));
    return 0;
}
