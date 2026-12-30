#include <stdio.h>

#define BITS_PER_BYTE 8

static void print_byte_bits(const unsigned char value)
{
    for (int bit_index = BITS_PER_BYTE - 1; bit_index >= 0; bit_index--) {
        printf("%d", (value >> bit_index) & 1);
    }
}

static void print_signed_and_bits(const signed char number)
{
    printf("%3d is ", number);
    print_byte_bits((unsigned char)number);
}

int main(void)
{
    for (signed char number = 3; number >= -3; number--) {
        print_signed_and_bits(number);
        printf("\n");
    }
    printf("\n");

    const signed char small_negative = -56;
    print_signed_and_bits(small_negative);
    printf("   (read as unsigned: %d)\n", (unsigned char)small_negative);

    const int minus_one = -1;
    printf("\n-1 as an int, read as unsigned: %u\n", (unsigned int)minus_one);
    printf("-1 as an int, in hex:           0x%x\n", (unsigned int)minus_one);
    return 0;
}
