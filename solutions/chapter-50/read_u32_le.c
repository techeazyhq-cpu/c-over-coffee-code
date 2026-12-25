/* Exercise 29: read_u32_le. Each byte is cast to uint32_t BEFORE the shift.
   Build: gcc -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -fsanitize=undefined
   Add -DNO_CAST to see the bug. */
#include <stdint.h>
#include <stdio.h>

#define BYTE_BITS 8u

static uint32_t read_u32_le(const unsigned char bytes[const static 4])
{
#ifdef NO_CAST
    /* bytes[3] becomes an int, and 0x80 << 24 does not fit in an int. */
    return (uint32_t)(bytes[0] | (bytes[1] << BYTE_BITS) | (bytes[2] << (2 * BYTE_BITS))
                      | (bytes[3] << (3 * BYTE_BITS)));
#else
    return (uint32_t)bytes[0] | ((uint32_t)bytes[1] << BYTE_BITS)
         | ((uint32_t)bytes[2] << (2 * BYTE_BITS))
         | ((uint32_t)bytes[3] << (3 * BYTE_BITS));
#endif
}

int main(void)
{
    const unsigned char small[4] = {0x78, 0x56, 0x34, 0x12};
    const unsigned char high[4] = {0x00, 0x00, 0x00, 0x80};
    const unsigned char all[4] = {0xFF, 0xFF, 0xFF, 0xFF};

    printf("0x%08x\n", (unsigned)read_u32_le(small));
    printf("0x%08x\n", (unsigned)read_u32_le(high));
    printf("0x%08x\n", (unsigned)read_u32_le(all));
    return 0;
}
