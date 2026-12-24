#include <stdint.h>
#include <stdio.h>

#define PACKET_SIZE 8

/* Build a 32-bit value from 4 bytes that are written most significant first.
   Only shifts are used, so it works on every machine at every address. */
static uint32_t read_u32_be(const unsigned char bytes[])
{
    return ((uint32_t)bytes[0] << 24) | ((uint32_t)bytes[1] << 16) |
           ((uint32_t)bytes[2] << 8) | (uint32_t)bytes[3];
}

/* The same, for bytes written least significant first. */
static uint32_t read_u32_le(const unsigned char bytes[])
{
    return ((uint32_t)bytes[3] << 24) | ((uint32_t)bytes[2] << 16) |
           ((uint32_t)bytes[1] << 8) | (uint32_t)bytes[0];
}

/* Write a value as 4 bytes, most significant first. */
static void write_u32_be(unsigned char bytes[], const uint32_t value)
{
    bytes[0] = (unsigned char)(value >> 24);
    bytes[1] = (unsigned char)(value >> 16);
    bytes[2] = (unsigned char)(value >> 8);
    bytes[3] = (unsigned char)value;
}

int main(void)
{
    const unsigned char packet[PACKET_SIZE] = {0x00, 0x00, 0x01, 0x2C,
                                               0x2C, 0x01, 0x00, 0x00};
    unsigned char out[PACKET_SIZE] = {0};

    /* Offset 1 is not a multiple of 4: no problem for shifts. */
    printf("big-endian    at 0: %u\n", (unsigned)read_u32_be(packet));
    printf("little-endian at 4: %u\n", (unsigned)read_u32_le(packet + 4));
    printf("big-endian    at 1: 0x%08x\n", (unsigned)read_u32_be(packet + 1));

    write_u32_be(out + 2, 300);
    printf("300 written big-endian at offset 2:");
    for (size_t i = 0; i < PACKET_SIZE; i++) {
        printf(" %02x", out[i]);
    }
    printf("\n");
    return 0;
}
