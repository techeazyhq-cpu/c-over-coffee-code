#include <stdio.h>

int main(void)
{
    const unsigned char plain = 200;
    const signed char signed_one = 200;   /* does not fit: implementation-defined */
    const unsigned short small = 65536;   /* does not fit: GCC warns */

    printf("unsigned char: %d\n", plain);
    printf("signed char:   %d\n", signed_one);
    printf("unsigned short holding 65536: %u\n", small);
    return 0;
}
