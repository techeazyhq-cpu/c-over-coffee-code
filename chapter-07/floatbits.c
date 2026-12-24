#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define FLOAT_SIGN_BIT      31
#define FLOAT_EXPONENT_TOP  30
#define FLOAT_EXPONENT_LOW  23
#define FLOAT_FRACTION_TOP  22

static void print_bit_range(const uint32_t bits, const int top, const int low)
{
    for (int bit_index = top; bit_index >= low; bit_index--) {
        printf("%u", (unsigned)((bits >> bit_index) & 1));
    }
}

static void print_float_bits(const float value)
{
    uint32_t bits;
    memcpy(&bits, &value, sizeof bits);   /* copy the 4 bytes, unchanged */

    printf("%-10g  sign=%u  exponent=", value, (unsigned)(bits >> FLOAT_SIGN_BIT));
    print_bit_range(bits, FLOAT_EXPONENT_TOP, FLOAT_EXPONENT_LOW);
    printf("  fraction=");
    print_bit_range(bits, FLOAT_FRACTION_TOP, 0);
    printf("  (0x%08X)\n", (unsigned)bits);
}

int main(void)
{
    print_float_bits(1.0f);
    print_float_bits(0.15625f);
    print_float_bits(-2.5f);
    print_float_bits(0.1f);
    return 0;
}
