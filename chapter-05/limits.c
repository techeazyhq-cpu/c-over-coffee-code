#include <stdio.h>
#include <limits.h>

int main(void)
{
    printf("char:  %d to %d\n", CHAR_MIN, CHAR_MAX);
    printf("short: %d to %d\n", SHRT_MIN, SHRT_MAX);
    printf("int:   %d to %d\n", INT_MIN, INT_MAX);
    printf("long:  %ld to %ld\n", LONG_MIN, LONG_MAX);
    printf("unsigned int max: %u\n", UINT_MAX);
    return 0;
}
