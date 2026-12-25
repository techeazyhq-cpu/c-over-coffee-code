#include <stdio.h>

int main(void)
{
    const int minus_one = -1;

    printf("as unsigned int:  %u\n", (unsigned int)minus_one);
    printf("as unsigned char: %u\n", (unsigned int)(unsigned char)minus_one);
    return 0;
}
