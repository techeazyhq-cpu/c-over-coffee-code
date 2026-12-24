#include <stdio.h>

int main(void)
{
    const int minus_eight = -8;
    const unsigned int as_unsigned = (unsigned int)minus_eight;

    printf("-8 / 2                 = %d\n", minus_eight / 2);
    printf("-8 >> 1 (signed)       = %d\n", minus_eight >> 1);
    printf("-7 / 2                 = %d\n", -7 / 2);
    printf("-7 >> 1 (signed)       = %d\n", -7 >> 1);
    printf("(unsigned)-8 >> 1      = %u\n", as_unsigned >> 1);
    printf("0x%X >> 1 = 0x%X\n", as_unsigned, as_unsigned >> 1);
    return 0;
}
