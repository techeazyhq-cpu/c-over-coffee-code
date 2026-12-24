#include <math.h>
#include <stdint.h>
#include <stdio.h>

#define MAGIC_NUMBER 0x5F3759DFU
#define HALF_FACTOR 0.5f
#define THREE_HALVES 1.5f

union float_bits {
    float value;
    uint32_t bits;
};

/* The famous trick from the Quake III Arena source: about 1 / sqrt(x). */
static float fast_inverse_sqrt(const float number)
{
    union float_bits view = {.value = number};

    view.bits = MAGIC_NUMBER - (view.bits >> 1);

    /* One step of Newton's method sharpens the guess. */
    return view.value * (THREE_HALVES -
                         (HALF_FACTOR * number * view.value * view.value));
}

int main(void)
{
    const float samples[] = {0.25f, 1.0f, 2.0f, 10.0f, 100.0f, 12345.0f};
    const size_t sample_count = sizeof samples / sizeof samples[0];

    printf("%10s  %12s  %12s  %10s\n", "x", "fast", "1/sqrtf(x)", "error %");
    for (size_t i = 0; i < sample_count; i++) {
        const float fast = fast_inverse_sqrt(samples[i]);
        const float exact = 1.0f / sqrtf(samples[i]);
        const double error = 100.0 * fabs((double)(fast - exact) / exact);

        printf("%10.2f  %12.6f  %12.6f  %10.4f\n",
               (double)samples[i], (double)fast, (double)exact, error);
    }
    return 0;
}
