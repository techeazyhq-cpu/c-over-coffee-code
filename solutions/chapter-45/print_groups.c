#include <stdint.h>
#include <stdio.h>

#include "bit_ops.h"

#define GROUP_BITS 4U

/* Prints a 32-bit value as eight groups of four bits: 0001 0010 0011 ... */
static void print_bits_in_groups(const uint32_t value)
{
    for (int index = (int)WORD_BITS - 1; index >= 0; index--) {
        putchar(test_bit(value, (unsigned int)index) ? '1' : '0');
        if (index % (int)GROUP_BITS == 0 && index != 0) {
            putchar(' ');
        }
    }
}

int main(void)
{
    const uint32_t values[] = { 0, 1, 0x12345678U, 0xFF8000U, 0xFFFFFFFFU };

    for (size_t i = 0; i < sizeof values / sizeof values[0]; i++) {
        printf("0x%08X  ", values[i]);
        print_bits_in_groups(values[i]);
        putchar('\n');
    }
    return 0;
}
