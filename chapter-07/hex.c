#include <stdio.h>

int main(void)
{
    const unsigned char number = 200;

    printf("decimal: %d\n", number);
    printf("hex:     %x\n", number);
    printf("hex:     0x%02X\n", number);
    printf("0xFF is  %d\n", 0xFF);
    printf("0x10 is  %d\n", 0x10);
    return 0;
}
