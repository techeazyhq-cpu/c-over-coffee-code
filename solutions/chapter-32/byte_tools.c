#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define HEADER_SIZE 6
#define NUMBER_COUNT 5
#define NUMBER_BYTES 4

static uint16_t read_u16_be(const unsigned char bytes[])
{
    return (uint16_t)(((uint16_t)bytes[0] << 8) | bytes[1]);
}

static uint16_t read_u16_le(const unsigned char bytes[])
{
    return (uint16_t)(((uint16_t)bytes[1] << 8) | bytes[0]);
}

static void write_u16_be(unsigned char bytes[], const uint16_t value)
{
    bytes[0] = (unsigned char)(value >> 8);
    bytes[1] = (unsigned char)value;
}

static uint32_t read_u32_be(const unsigned char bytes[])
{
    return ((uint32_t)bytes[0] << 24) | ((uint32_t)bytes[1] << 16) |
           ((uint32_t)bytes[2] << 8) | (uint32_t)bytes[3];
}

static void write_u32_be(unsigned char bytes[], const uint32_t value)
{
    bytes[0] = (unsigned char)(value >> 24);
    bytes[1] = (unsigned char)(value >> 16);
    bytes[2] = (unsigned char)(value >> 8);
    bytes[3] = (unsigned char)value;
}

static uint64_t read_u64_be(const unsigned char bytes[])
{
    uint64_t value = 0;

    for (int index = 0; index < 8; index++) {
        value = (value << 8) | (uint64_t)bytes[index];
    }
    return value;
}

static void write_u64_be(unsigned char bytes[], const uint64_t value)
{
    for (int index = 0; index < 8; index++) {
        bytes[index] = (unsigned char)(value >> (8 * (7 - index)));
    }
}

static int is_big_endian(void)
{
    const union {
        uint32_t word;
        unsigned char bytes[4];
    } probe = {.word = 0x01020304u};

    return probe.bytes[0] == 1;
}

static uint16_t swap_u16(const uint16_t value)
{
    return (uint16_t)((value >> 8) | (value << 8));
}

static uint32_t swap_u32(const uint32_t value)
{
    return (value >> 24) | ((value >> 8) & 0x0000FF00u) |
           ((value << 8) & 0x00FF0000u) | (value << 24);
}

static uint64_t swap_u64(const uint64_t value)
{
    return ((uint64_t)swap_u32((uint32_t)value) << 32) |
           swap_u32((uint32_t)(value >> 32));
}

static void fill_header(unsigned char out[], const uint16_t version,
                        const uint32_t length)
{
    write_u16_be(out, version);
    write_u32_be(out + 2, length);
}

static void parse_header(const unsigned char in[], uint16_t *const version,
                         uint32_t *const length)
{
    *version = read_u16_be(in);
    *length = read_u32_be(in + 2);
}

static void store_numbers(unsigned char out[], const uint32_t numbers[])
{
    for (size_t index = 0; index < NUMBER_COUNT; index++) {
        write_u32_be(out + index * NUMBER_BYTES, numbers[index]);
    }
}

static void load_numbers(const unsigned char in[], uint32_t numbers[])
{
    for (size_t index = 0; index < NUMBER_COUNT; index++) {
        numbers[index] = read_u32_be(in + index * NUMBER_BYTES);
    }
}

int main(void)
{
    const unsigned char sample[] = {0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0};

    printf("u16 be 0x%04x, u16 le 0x%04x\n", read_u16_be(sample),
           read_u16_le(sample));

    unsigned char two[2] = {0};

    write_u16_be(two, 0xABCD);
    printf("write_u16_be 0xABCD: %02x %02x\n", two[0], two[1]);

    printf("u64 be 0x%016llx\n", (unsigned long long)read_u64_be(sample));

    unsigned char eight[8] = {0};

    write_u64_be(eight, 0x0102030405060708ULL);
    printf("write_u64_be:");
    for (int index = 0; index < 8; index++) {
        printf(" %02x", eight[index]);
    }
    printf("\n");

    printf("this machine is %s-endian\n", is_big_endian() ? "big" : "little");
    printf("swap_u16 %s, swap_u64 %s\n",
           swap_u16(0x1234) == __builtin_bswap16(0x1234) ? "ok" : "UNEXPECTED",
           swap_u64(0x0102030405060708ULL)
                   == __builtin_bswap64(0x0102030405060708ULL)
               ? "ok"
               : "UNEXPECTED");

    unsigned char header[HEADER_SIZE];
    uint16_t version = 0;
    uint32_t length = 0;

    fill_header(header, 0x0102, 0x03040506);
    printf("header:");
    for (int index = 0; index < HEADER_SIZE; index++) {
        printf(" %02x", header[index]);
    }
    parse_header(header, &version, &length);
    printf("\nparsed: version 0x%04x, length 0x%08x\n", version,
           (unsigned)length);

    const uint32_t numbers[NUMBER_COUNT] = {1, 258, 65536, 0x12345678, 0xFFFFFFFFu};
    uint32_t back[NUMBER_COUNT] = {0};
    uint32_t swapped_back[NUMBER_COUNT] = {0};
    uint32_t swapped_in[NUMBER_COUNT];
    unsigned char buffer[NUMBER_COUNT * NUMBER_BYTES];

    store_numbers(buffer, numbers);
    load_numbers(buffer, back);
    for (size_t index = 0; index < NUMBER_COUNT; index++) {
        swapped_in[index] = swap_u32(numbers[index]);
    }
    store_numbers(buffer, swapped_in);
    load_numbers(buffer, swapped_back);
    printf("round trip %s; after swap_u32 first, the numbers read back are",
           memcmp(numbers, back, sizeof numbers) == 0 ? "ok" : "UNEXPECTED");
    for (size_t index = 0; index < NUMBER_COUNT; index++) {
        printf(" 0x%x", (unsigned)swapped_back[index]);
    }
    printf("\n");
    return 0;
}
