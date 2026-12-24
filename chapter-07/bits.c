#include <stdio.h>

#define BITS_PER_BYTE 8

/* Prints the 8 switches of one byte.
   How it works comes later, in the bit manipulation chapter. */
static void print_byte_bits(const unsigned char value)
{
    for (int bit_index = BITS_PER_BYTE - 1; bit_index >= 0; bit_index--) {
        printf("%d", (value >> bit_index) & 1);
    }
}

static void print_number_and_bits(const unsigned char number)
{
    printf("%3d is ", number);
    print_byte_bits(number);
    printf("\n");
}

int main(void)
{
    print_number_and_bits(13);
    print_number_and_bits(200);
    print_number_and_bits(255);
    return 0;
}
