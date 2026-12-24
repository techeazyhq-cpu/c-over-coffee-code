#include <stdbit.h>
#include <stdio.h>

int main(void)
{
    const unsigned int open_tables = 0xF0u;    /* 1111 0000 */

    printf("tables open     : %u\n", stdc_count_ones(open_tables));
    printf("leading zeros   : %u\n", stdc_leading_zeros(open_tables));
    printf("trailing zeros  : %u\n", stdc_trailing_zeros(open_tables));
    printf("in binary       : %b\n", open_tables);
    printf("with a prefix   : %#b\n", open_tables);
    return 0;
}
