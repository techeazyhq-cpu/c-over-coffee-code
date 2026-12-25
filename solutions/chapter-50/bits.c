/* Exercises 27 and 28: get_bit and set_bits without a bad shift.
   Build: gcc -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -fsanitize=undefined */
#include <stdint.h>
#include <stdio.h>

#define WORD_BITS 32u
#define BYTE_BITS 8u

static unsigned int get_bit(const uint32_t word, const unsigned int index)
{
    if (index >= WORD_BITS) {
        return 0;                              /* no shift by 32 or more */
    }
    return (word >> index) & 1u;
}

/* Sets bit number bit_index of a whole array of bytes. The shift is always
   0..7 because the byte is chosen first. Returns 0 if the index is outside. */
static int set_bit(uint8_t buffer[const], const size_t buffer_size,
                   const size_t bit_index)
{
    const size_t byte_index = bit_index / BYTE_BITS;

    if (byte_index >= buffer_size) {
        return 0;
    }
    const unsigned int shift = (unsigned int)(bit_index % BYTE_BITS);
    const uint8_t mask = (uint8_t)(1u << shift);

    buffer[byte_index] = (uint8_t)(buffer[byte_index] | mask);
    return 1;
}

int main(void)
{
    const uint32_t word = 0x80000001u;

    printf("get_bit: 0 -> %u, 1 -> %u, 31 -> %u, 32 -> %u, 33 -> %u, 4000000000 -> %u\n",
           get_bit(word, 0), get_bit(word, 1), get_bit(word, 31),
           get_bit(word, 32), get_bit(word, 33), get_bit(word, 4000000000u));

    uint8_t seats[3] = {0, 0, 0};
    const size_t wanted[] = {0, 7, 8, 13, 23, 24, 1000};

    for (size_t index = 0; index < sizeof wanted / sizeof wanted[0]; index++) {
        if (!set_bit(seats, sizeof seats, wanted[index])) {
            printf("bit %zu is outside the buffer\n", wanted[index]);
        }
    }
    printf("seats: %02x %02x %02x\n", seats[0], seats[1], seats[2]);
    return 0;
}
