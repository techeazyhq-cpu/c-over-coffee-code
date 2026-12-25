#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* The format document must say: "marks are an IEEE 754 binary32 number,
   written as four bytes, least significant byte first; NaN and infinity
   are not allowed". */

static_assert(sizeof(float) == sizeof(uint32_t), "float must have 32 bits");

#define U32_SIZE 4
#define NAN_BITS 0x7FC00000u

static void put_u32(unsigned char bytes[], const uint32_t value)
{
    bytes[0] = (unsigned char)value;
    bytes[1] = (unsigned char)(value >> 8);
    bytes[2] = (unsigned char)(value >> 16);
    bytes[3] = (unsigned char)(value >> 24);
}

static uint32_t get_u32(const unsigned char bytes[])
{
    return (uint32_t)bytes[0] | ((uint32_t)bytes[1] << 8) |
           ((uint32_t)bytes[2] << 16) | ((uint32_t)bytes[3] << 24);
}

static bool put_marks(unsigned char bytes[], const float marks)
{
    uint32_t bits = 0;

    if (!isfinite(marks)) {
        return false;
    }
    memcpy(&bits, &marks, sizeof bits);    /* no union, no pointer cast */
    put_u32(bytes, bits);
    return true;
}

static bool get_marks(const unsigned char bytes[], float *const marks)
{
    const uint32_t bits = get_u32(bytes);

    memcpy(marks, &bits, sizeof *marks);
    return isfinite(*marks);               /* never trust the file */
}

int main(void)
{
    const float samples[] = {78.5f, 91.3f, 0.1f, 100.0f};
    unsigned char bytes[U32_SIZE];

    for (size_t i = 0; i < sizeof samples / sizeof samples[0]; i++) {
        float back = 0.0f;

        put_marks(bytes, samples[i]);
        get_marks(bytes, &back);
        printf("%-6.1f -> %02x %02x %02x %02x -> %.9f (same: %s)\n",
               (double)samples[i], bytes[0], bytes[1], bytes[2], bytes[3],
               (double)back, back == samples[i] ? "yes" : "no");
    }
    printf("infinity can be saved: %s\n",
           put_marks(bytes, INFINITY) ? "yes" : "no");
    put_u32(bytes, NAN_BITS);

    float from_file = 0.0f;

    printf("NaN in the file is accepted: %s\n",
           get_marks(bytes, &from_file) ? "yes" : "no");
    return 0;
}
