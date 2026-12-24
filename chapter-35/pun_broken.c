#include <stdint.h>
#include <stdio.h>

/* Writes through two pointers of different types, then reads the float. */
static float store_both(float *const as_float, uint32_t *const as_bits)
{
    *as_float = 1.0f;
    *as_bits = 0;
    return *as_float;
}

int main(void)
{
    float shared = 5.0f;
    const float result = store_both(&shared, (uint32_t *)&shared);

    printf("result = %.1f (the bytes are all zero, so it should be 0.0)\n",
           (double)result);
    return 0;
}
