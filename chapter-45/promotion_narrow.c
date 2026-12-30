#include <stdint.h>
#include <stdio.h>

int main(void)
{
    const uint8_t flags = 0x0F;

    printf("flags      = 0x%02X\n", flags);
    printf("~flags     = 0x%X\n", (unsigned int)~flags);

    if (~flags == 0xF0) {
        puts("~flags == 0xF0: equal");
    } else {
        puts("~flags == 0xF0: NOT equal");
    }

    if ((uint8_t)~flags == 0xF0) {
        puts("(uint8_t)~flags == 0xF0: equal");
    } else {
        puts("(uint8_t)~flags == 0xF0: NOT equal");
    }

    const uint8_t top_bit = 0x80;

    printf("\ntop_bit << 1           = 0x%X\n", (unsigned int)(top_bit << 1));
    printf("(uint8_t)(top_bit << 1) = 0x%X\n",
           (unsigned int)(uint8_t)(top_bit << 1));
    return 0;
}
