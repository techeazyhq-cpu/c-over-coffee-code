#include <inttypes.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define FLOAT_SIGN_SHIFT 31
#define FLOAT_EXPONENT_SHIFT 23
#define FLOAT_EXPONENT_MASK 0xFFU
#define FLOAT_MANTISSA_MASK 0x7FFFFFU
#define DOUBLE_SIGN_SHIFT 63
#define DOUBLE_EXPONENT_SHIFT 52
#define DOUBLE_EXPONENT_MASK 0x7FFU
#define DOUBLE_MANTISSA_MASK UINT64_C(0xFFFFFFFFFFFFF)

union number_view {
    float value;
    uint32_t bits;
};

union double_view {
    double value;
    uint64_t bits;
};

static bool is_negative(const float value)
{
    const union number_view view = {.value = value};

    return (view.bits >> FLOAT_SIGN_SHIFT) != 0;
}

/* Adds 1 to the bits of a positive float: the very next float above it. */
static float next_float_up(const float value)
{
    union number_view view = {.value = value};

    view.bits += 1;
    return view.value;
}

/* A NaN has all exponent bits set and a non-zero mantissa. */
static bool is_nan_bits(const uint32_t bits)
{
    return ((bits >> FLOAT_EXPONENT_SHIFT) & FLOAT_EXPONENT_MASK)
               == FLOAT_EXPONENT_MASK
        && (bits & FLOAT_MANTISSA_MASK) != 0;
}

static void print_double_parts(const double value)
{
    const union double_view view = {.value = value};

    printf("%10.3f  sign %" PRIu64 "  exponent %4" PRIu64
           " (%+5d)  mantissa 0x%013" PRIx64 "\n",
           value, view.bits >> DOUBLE_SIGN_SHIFT,
           (view.bits >> DOUBLE_EXPONENT_SHIFT) & DOUBLE_EXPONENT_MASK,
           (int)((view.bits >> DOUBLE_EXPONENT_SHIFT) & DOUBLE_EXPONENT_MASK)
               - 1023,
           view.bits & DOUBLE_MANTISSA_MASK);
}

int main(void)
{
    printf("is_negative(-0.0f) = %d, is_negative(2.5f) = %d, is_negative(-2.5f) = %d\n",
           is_negative(-0.0f), is_negative(2.5f), is_negative(-2.5f));

    const float samples[] = {1.0f, 1000.0f, 1000000.0f, 16777216.0f};

    for (size_t index = 0; index < sizeof samples / sizeof samples[0]; index++) {
        const float up = next_float_up(samples[index]);

        printf("%12.1f -> next up %.7f  gap %g  (nextafterf says %g)\n",
               (double)samples[index], (double)up,
               (double)(up - samples[index]),
               (double)(nextafterf(samples[index], INFINITY) - samples[index]));
    }

    const union number_view my_nan = {.value = NAN};
    const union number_view one = {.value = 1.0f};
    const union number_view infinity = {.value = INFINITY};

    printf("is_nan_bits(NAN) = %d, (1.0f) = %d, (INFINITY) = %d\n",
           is_nan_bits(my_nan.bits), is_nan_bits(one.bits),
           is_nan_bits(infinity.bits));

    print_double_parts(0.1);
    print_double_parts(1.0);
    print_double_parts(-123.456);
    return 0;
}
