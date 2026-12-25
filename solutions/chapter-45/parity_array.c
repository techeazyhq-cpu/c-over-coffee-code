#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define MESSAGE_SIZE 8U
#define FRAME_SIZE (MESSAGE_SIZE + 1U)      /* the data plus one parity byte */

/* XOR of every byte: bit k of the result is the parity of all bit k's. */
static uint8_t parity_byte(const uint8_t data[], const size_t length)
{
    uint8_t parity = 0;

    for (size_t i = 0; i < length; i++) {
        parity ^= data[i];
    }
    return parity;
}

static void add_parity(uint8_t frame[], const size_t data_length)
{
    frame[data_length] = parity_byte(frame, data_length);
}

/* XOR of the data AND the parity byte must be 0 when nothing is damaged. */
static bool frame_is_ok(const uint8_t frame[], const size_t frame_length)
{
    return parity_byte(frame, frame_length) == 0;
}

static void flip_bit_in_frame(uint8_t frame[], const size_t byte_index,
                              const unsigned int bit_index)
{
    frame[byte_index] ^= (uint8_t)(1U << bit_index);
}

int main(void)
{
    uint8_t frame[FRAME_SIZE];

    memcpy(frame, "latte 42", MESSAGE_SIZE);
    add_parity(frame, MESSAGE_SIZE);
    printf("parity byte = 0x%02X, frame ok: %s\n", frame[MESSAGE_SIZE],
           frame_is_ok(frame, FRAME_SIZE) ? "yes" : "no");
    assert(frame_is_ok(frame, FRAME_SIZE));

    flip_bit_in_frame(frame, 3, 5);
    printf("one bit flipped in byte 3:   frame ok: %s\n",
           frame_is_ok(frame, FRAME_SIZE) ? "yes" : "no");
    assert(!frame_is_ok(frame, FRAME_SIZE));

    flip_bit_in_frame(frame, 6, 5);
    printf("a second flip, same bit place in byte 6: frame ok: %s\n",
           frame_is_ok(frame, FRAME_SIZE) ? "yes" : "no");
    assert(!frame_is_ok(frame, FRAME_SIZE) == false);   /* missed! */

    flip_bit_in_frame(frame, 6, 5);
    flip_bit_in_frame(frame, 6, 1);
    printf("two flips in different bit places:      frame ok: %s\n",
           frame_is_ok(frame, FRAME_SIZE) ? "yes" : "no");
    assert(!frame_is_ok(frame, FRAME_SIZE));
    return 0;
}
