#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define WORD_BITS 32U

static uint32_t rotate_left_unchecked(const uint32_t value,
                                   const unsigned int count)
{
    return (value << count) | (value >> (WORD_BITS - count));
}

static uint32_t rotate_left(const uint32_t value, const unsigned int count)
{
    const unsigned int safe_count = count % WORD_BITS;

    const unsigned int back_count = (WORD_BITS - safe_count) % WORD_BITS;

    return (value << safe_count) | (value >> back_count);
}

int main(const int argc, const char *const argv[])
{
    const unsigned int count =
        argc > 1 ? (unsigned int)strtoul(argv[1], NULL, 10) : 8U;
    const uint32_t value = 0x12345678U;

    printf("%-22s= 0x%08X\n", "value", value);
    printf("%-22s= %u\n", "count", count);
    printf("%-22s= 0x%08X\n", "rotate_left", rotate_left(value, count));
    printf("%-22s= 0x%08X\n", "rotate_left_unchecked",
           rotate_left_unchecked(value, count));
    return 0;
}
