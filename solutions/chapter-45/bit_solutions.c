#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "bit_ops.h"

#define NIBBLE_BITS 4U
#define BYTE_BITS 8U

/* Exercise 26: are all the bits of the mask on? Is at least one on? */
static bool test_bits_all(const uint32_t value, const uint32_t mask)
{
    return (value & mask) == mask;
}

static bool test_bits_any(const uint32_t value, const uint32_t mask)
{
    return (value & mask) != 0;
}

/* Exercise 27: turn bit 0 into bit 31, bit 1 into bit 30, and so on. */
static uint32_t reverse_bits(const uint32_t value)
{
    uint32_t result = 0;

    for (unsigned int index = 0; index < WORD_BITS; index++) {
        if (test_bit(value, index)) {
            result = set_bit(result, WORD_BITS - 1U - index);
        }
    }
    return result;
}

/* Exercise 28: the index of the highest 1. For 0 there is none; we return 0
   and the caller must check for zero first. */
static unsigned int highest_set_bit(const uint32_t value)
{
    unsigned int index = 0;
    uint32_t rest = value;

    while (rest > 1) {
        rest >>= 1;
        index++;
    }
    return index;
}

/* Exercise 29 */
static bool is_power_of_two(const uint32_t value)
{
    return value != 0 && (value & (value - 1)) == 0;
}

/* Exercise 30: spread the top bit downwards, then add 1. */
static uint32_t next_power_of_two(const uint32_t value)
{
    if (value == 0) {
        return 1;
    }
    uint32_t spread = value - 1;

    spread |= spread >> 1;
    spread |= spread >> 2;
    spread |= spread >> 4;
    spread |= spread >> 8;
    spread |= spread >> 16;
    return spread + 1;   /* wraps to 0 when value is above 2^31 */
}

/* Exercise 32 */
static uint8_t swap_nibbles(const uint8_t value)
{
    return (uint8_t)((value << NIBBLE_BITS) | (value >> NIBBLE_BITS));
}

/* Exercise 34 */
static unsigned int hamming_distance(const uint32_t first,
                                     const uint32_t second)
{
    return count_bits(first ^ second);
}

/* Exercise 35 */
static uint8_t gray_code(const uint8_t value)
{
    return (uint8_t)(value ^ (value >> 1));
}

static void print_byte(const uint8_t value)
{
    for (int index = (int)BYTE_BITS - 1; index >= 0; index--) {
        putchar(((value >> index) & 1U) != 0 ? '1' : '0');
    }
}

int main(void)
{
    /* Exercise 25: the header's functions, checked with assert. */
    assert(set_bit(0, 3) == 0x08);
    assert(clear_bit(0xFF, 0) == 0xFE);
    assert(toggle_bit(0x0F, 4) == 0x1F);
    assert(count_bits(0xF0F0) == 8);

    const uint32_t sign_and_window = bit_mask(0) | bit_mask(1);

    assert(test_bits_all(bit_mask(0) | bit_mask(1) | bit_mask(5), sign_and_window));
    assert(!test_bits_all(bit_mask(0), sign_and_window));
    assert(test_bits_any(bit_mask(0), sign_and_window));
    assert(!test_bits_any(bit_mask(5), sign_and_window));
    assert(test_bits_all(0, 0));            /* an empty mask: all, vacuously */
    assert(!test_bits_any(0xFF, 0));        /* an empty mask: none on */

    assert(reverse_bits(1) == 0x80000000U);
    assert(reverse_bits(0x80000000U) == 1);
    assert(reverse_bits(reverse_bits(0x12345678U)) == 0x12345678U);

    assert(highest_set_bit(1) == 0);
    assert(highest_set_bit(88) == 6);
    assert(highest_set_bit(0x80000000U) == 31);

    assert(is_power_of_two(64) && !is_power_of_two(0) && !is_power_of_two(88));
    assert(next_power_of_two(0) == 1);
    assert(next_power_of_two(64) == 64);
    assert(next_power_of_two(65) == 128);
    assert(next_power_of_two(1000) == 1024);

    assert(swap_nibbles(0xAB) == 0xBA);
    assert(hamming_distance(0xFF, 0x0F) == 4);
    assert(hamming_distance(5, 5) == 0);

    puts("all checks passed");
    for (uint8_t value = 0; value < 16; value++) {
        printf("%2u -> ", value);
        print_byte(gray_code(value));
        putchar('\n');
    }
    return 0;
}
