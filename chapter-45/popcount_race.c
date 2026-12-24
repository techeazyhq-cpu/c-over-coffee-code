#include <stdint.h>
#include <stdio.h>
#include <time.h>

#include "bit_ops.h"

#define ROUND_COUNT 100000000UL
#define TABLE_SIZE 256U
#define BYTE_BITS 8U
#define BYTE_MASK 0xFFU

static uint8_t bits_in_byte[TABLE_SIZE];

/* Three shifts and three xors give a stream of "random looking" numbers. */
static uint32_t next_random(const uint32_t state)
{
    uint32_t next = state;

    next ^= next << 13;
    next ^= next >> 17;
    next ^= next << 5;
    return next;
}

static unsigned int count_by_looking(const uint32_t value)
{
    unsigned int count = 0;

    for (unsigned int index = 0; index < WORD_BITS; index++) {
        count += (value >> index) & 1U;
    }
    return count;
}

static unsigned int count_by_table(const uint32_t value)
{
    unsigned int count = 0;

    for (unsigned int shift = 0; shift < WORD_BITS; shift += BYTE_BITS) {
        count += bits_in_byte[(value >> shift) & BYTE_MASK];
    }
    return count;
}

static unsigned int count_by_builtin(const uint32_t value)
{
    return (unsigned int)__builtin_popcount(value);
}

static void build_table(void)
{
    for (unsigned int byte = 0; byte < TABLE_SIZE; byte++) {
        bits_in_byte[byte] = (uint8_t)count_bits(byte);
    }
}

static void race(const char name[], unsigned int (*const counter)(uint32_t))
{
    uint32_t state = 2463534242U;
    unsigned long total = 0;
    const clock_t start = clock();

    for (unsigned long round = 0; round < ROUND_COUNT; round++) {
        state = next_random(state);
        total += counter(state);
    }
    const double seconds = (double)(clock() - start) / CLOCKS_PER_SEC;

    printf("%-22s total = %lu   %.2f seconds\n", name, total, seconds);
}

int main(void)
{
    build_table();
    race("look at every bit", count_by_looking);
    race("remove the lowest bit", count_bits);
    race("table of 256 bytes", count_by_table);
    race("__builtin_popcount", count_by_builtin);
    return 0;
}
