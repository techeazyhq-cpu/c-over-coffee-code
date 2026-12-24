#include <stdio.h>

int main(void)
{
    unsigned char a = 200;
    signed char b = (signed char)200;

    printf("as unsigned char: %d\n", a);
    printf("as signed char:   %d\n", b);
    return 0;
}
