#include <arpa/inet.h>
#include <stdint.h>
#include <stdio.h>

/* Swap the order of the four bytes of a value, using only shifts. */
static uint32_t swap_u32(const uint32_t value)
{
    return (value >> 24) | ((value >> 8) & 0x0000FF00u) |
           ((value << 8) & 0x00FF0000u) | (value << 24);
}

int main(void)
{
    const uint32_t number = 0x12345678;

    printf("original    : 0x%08x\n", (unsigned)number);
    printf("my swap     : 0x%08x\n", (unsigned)swap_u32(number));
    printf("htonl       : 0x%08x\n", (unsigned)htonl(number));
    printf("bswap       : 0x%08x\n", (unsigned)__builtin_bswap32(number));
    printf("swap twice  : 0x%08x\n", (unsigned)swap_u32(swap_u32(number)));
    return 0;
}
