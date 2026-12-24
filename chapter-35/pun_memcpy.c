#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* Copy the bytes out. Safe, and a good compiler turns it into one move. */
static uint32_t bits_of_float(const float value)
{
    uint32_t bits = 0;

    memcpy(&bits, &value, sizeof bits);
    return bits;
}

int main(void)
{
    printf("bits of 1.0 = 0x%08X\n", bits_of_float(1.0f));
    printf("bits of 0.1 = 0x%08X\n", bits_of_float(0.1f));
    return 0;
}
