#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "bit_ops.h"

#define ALIGNMENT 16U

static bool is_power_of_two(const uint32_t value)
{
    return value != 0 && (value & (value - 1)) == 0;
}

/* Keeps only the lowest bit that is on: 0b01011000 becomes 0b00001000. */
static uint32_t lowest_set_bit(const uint32_t value)
{
    return value & (~value + 1U);
}

/* Rounds up to a multiple of "step", which must be a power of two. */
static uint32_t round_up(const uint32_t value, const uint32_t step)
{
    return (value + step - 1U) & ~(step - 1U);
}

/* The middle of two numbers, without the risk of "first + second" wrapping. */
static uint32_t middle(const uint32_t first, const uint32_t second)
{
    return (first & second) + ((first ^ second) >> 1);
}

int main(void)
{
    const uint32_t samples[] = {0, 1, 6, 16, 88, 1024, 1000};

    puts("value  power_of_two  lowest_bit  without_lowest  odd");
    const size_t sample_count = sizeof samples / sizeof samples[0];

    for (size_t index = 0; index < sample_count; index++) {
        const uint32_t value = samples[index];

        printf("%5u  %-12s  %10u  %14u  %s\n", value,
               is_power_of_two(value) ? "yes" : "no", lowest_set_bit(value),
               value & (value - 1), (value & 1U) != 0 ? "yes" : "no");
    }

    puts("\nRound up to a multiple of 16 (the malloc alignment):");
    for (uint32_t size = 1; size <= 40; size += 13) {
        printf("  %2u -> %2u\n", size, round_up(size, ALIGNMENT));
    }

    const uint32_t big_first = 3000000000U;
    const uint32_t big_second = 4000000000U;

    puts("\nThe middle of 3000000000 and 4000000000:");
    printf("  (first + second) / 2 = %u   <- the sum wrapped around\n",
           (big_first + big_second) / 2);
    printf("  middle(first, second) = %u\n", middle(big_first, big_second));
    return 0;
}
