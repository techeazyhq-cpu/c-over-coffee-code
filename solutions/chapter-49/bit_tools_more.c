#include <stdbit.h>
#include <stdio.h>
int main(void)
{
    const unsigned int open_tables = 0xF0u;
    const unsigned int none = 0u;
    printf("width of 0xF0   : %u\n", stdc_bit_width(open_tables));
    printf("width of 0      : %u\n", stdc_bit_width(none));
    printf("first leading 1 : %u\n", stdc_first_leading_one(open_tables));
    printf("first leading 1 of 0: %u\n", stdc_first_leading_one(none));
    printf("first trailing 1: %u\n", stdc_first_trailing_one(open_tables));
    printf("single 0xF0: %d, 0x80: %d, 0: %d\n", (int)stdc_has_single_bit(open_tables), (int)stdc_has_single_bit(0x80u), (int)stdc_has_single_bit(none));
    printf("bit_ceil(100): %u, bit_floor(100): %u\n", stdc_bit_ceil(100u), stdc_bit_floor(100u));
    printf("leading zeros of 0: %u, trailing zeros of 0: %u\n", stdc_leading_zeros(none), stdc_trailing_zeros(none));
    return 0;
}
