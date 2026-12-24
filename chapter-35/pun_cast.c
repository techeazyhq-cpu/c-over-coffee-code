#include <stdint.h>
#include <stdio.h>

/* The tempting way: tell the compiler a float is "really" a uint32_t. */
int main(void)
{
    const float value = 1.0f;
    const uint32_t bits = *(const uint32_t *)&value;

    printf("bits of %.1f = 0x%08X\n", (double)value, bits);
    return 0;
}
