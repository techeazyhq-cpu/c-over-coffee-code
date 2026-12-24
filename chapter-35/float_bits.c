#include <stdint.h>
#include <stdio.h>

#define SIGN_SHIFT 31
#define EXPONENT_SHIFT 23
#define EXPONENT_MASK 0xFFU
#define MANTISSA_MASK 0x7FFFFFU
#define EXPONENT_BIAS 127

/* The same four bytes, seen as a float and as a 32-bit whole number. */
union float_bits {
    float value;
    uint32_t bits;
};

static void print_float_parts(const float value)
{
    const union float_bits view = {.value = value};
    const uint32_t sign = view.bits >> SIGN_SHIFT;
    const uint32_t exponent = (view.bits >> EXPONENT_SHIFT) & EXPONENT_MASK;
    const uint32_t mantissa = view.bits & MANTISSA_MASK;

    printf("%10.4f  bits = 0x%08X  sign = %u  exponent = %3u (%+4d)  "
           "mantissa = 0x%06X\n",
           (double)value, view.bits, sign, exponent,
           (int)exponent - EXPONENT_BIAS, mantissa);
}

int main(void)
{
    print_float_parts(1.0f);
    print_float_parts(2.0f);
    print_float_parts(0.5f);
    print_float_parts(-2.5f);
    print_float_parts(0.1f);
    print_float_parts(0.0f);
    return 0;
}
