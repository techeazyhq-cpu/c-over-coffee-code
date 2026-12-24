#include <stdint.h>
#include <stdio.h>

#define U32_SIZE 4

/* Write a value as 4 bytes, least significant byte first. */
static void put_u32(unsigned char bytes[], const uint32_t value)
{
    bytes[0] = (unsigned char)value;
    bytes[1] = (unsigned char)(value >> 8);
    bytes[2] = (unsigned char)(value >> 16);
    bytes[3] = (unsigned char)(value >> 24);
}

/* Read the 4 bytes back, whatever the machine's own byte order is. */
static uint32_t get_u32(const unsigned char bytes[])
{
    return (uint32_t)bytes[0] | ((uint32_t)bytes[1] << 8) |
           ((uint32_t)bytes[2] << 16) | ((uint32_t)bytes[3] << 24);
}

int main(void)
{
    unsigned char bytes[U32_SIZE];
    const uint32_t original = 0x01020304u;

    put_u32(bytes, original);
    printf("bytes in the file: %02x %02x %02x %02x\n", bytes[0], bytes[1],
           bytes[2], bytes[3]);
    printf("read back: 0x%08x\n", (unsigned)get_u32(bytes));
    return 0;
}
