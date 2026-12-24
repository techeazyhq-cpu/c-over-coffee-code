#include <stdio.h>

/* A whole number and its lowest byte share the same room. */
union overlay {
    unsigned int whole;
    unsigned char first_byte;
};

int main(void)
{
    union overlay box = {0};

    box.whole = 0x12345678U;
    printf("after whole = 0x12345678   : whole = 0x%08X\n", box.whole);

    box.first_byte = 0xAA;
    printf("after first_byte = 0xAA    : whole = 0x%08X\n", box.whole);

    box.whole = 0;
    box.first_byte = 65;
    printf("whole = 0, first_byte = 65 : whole = %u\n", box.whole);
    return 0;
}
