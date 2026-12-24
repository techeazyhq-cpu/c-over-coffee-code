#ifndef BIT_OPS_H
#define BIT_OPS_H

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>

#define WORD_BITS 32U

/* A word with only bit "index" turned on. Bit 0 is the rightmost one. */
static inline uint32_t bit_mask(const unsigned int index)
{
    assert(index < WORD_BITS);
    return UINT32_C(1) << index;
}

static inline bool test_bit(const uint32_t value, const unsigned int index)
{
    return (value & bit_mask(index)) != 0;
}

static inline uint32_t set_bit(const uint32_t value, const unsigned int index)
{
    return value | bit_mask(index);
}

static inline uint32_t clear_bit(const uint32_t value, const unsigned int index)
{
    return value & ~bit_mask(index);
}

static inline uint32_t toggle_bit(const uint32_t value,
                                  const unsigned int index)
{
    return value ^ bit_mask(index);
}

/* Counts the bits that are on. Each turn removes the lowest one. */
static inline unsigned int count_bits(const uint32_t value)
{
    unsigned int count = 0;
    uint32_t rest = value;

    while (rest != 0) {
        rest &= rest - 1;
        count++;
    }
    return count;
}

/* A word with the lowest "width" bits on: width 3 gives 0b111. */
static inline uint32_t field_mask(const unsigned int width)
{
    assert(width > 0 && width < WORD_BITS);
    return (UINT32_C(1) << width) - 1;
}

/* Reads "width" bits that start at bit "shift". */
static inline uint32_t get_field(const uint32_t value, const unsigned int shift,
                                 const unsigned int width)
{
    return (value >> shift) & field_mask(width);
}

/* Returns value with that group of bits replaced by "field". */
static inline uint32_t set_field(const uint32_t value, const unsigned int shift,
                                 const unsigned int width,
                                 const uint32_t field)
{
    const uint32_t mask = field_mask(width) << shift;

    return (value & ~mask) | ((field << shift) & mask);
}

#endif
