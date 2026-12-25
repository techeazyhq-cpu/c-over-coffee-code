#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#define BYTE_MASK 0xFFU
#define SHIFT_3_BYTES 24U
#define SHIFT_2_BYTES 16U
#define SHIFT_1_BYTE 8U

/* Reverses the four bytes with shifts, masks and OR only (see Chapter 32). */
static uint32_t swap_bytes(const uint32_t value)
{
    return ((value & BYTE_MASK) << SHIFT_3_BYTES)
           | (((value >> SHIFT_1_BYTE) & BYTE_MASK) << SHIFT_2_BYTES)
           | (((value >> SHIFT_2_BYTES) & BYTE_MASK) << SHIFT_1_BYTE)
           | (value >> SHIFT_3_BYTES);
}

int main(void)
{
    const uint32_t value = 0x12345678U;

    printf("0x%08X -> 0x%08X\n", value, swap_bytes(value));
    assert(swap_bytes(value) == 0x78563412U);
    assert(swap_bytes(swap_bytes(value)) == value);
    assert(swap_bytes(0) == 0);
    assert(swap_bytes(0xFF) == 0xFF000000U);
    assert(swap_bytes(0xFFFFFFFFU) == 0xFFFFFFFFU);
    puts("all checks passed");
    return 0;
}
