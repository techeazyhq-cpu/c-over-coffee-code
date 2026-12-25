/* Exercise 19: a binary report file with a signature, a version, a count,
   the lines and a checksum. The reader refuses damaged files.
   Build: gcc -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -O2
   Use:   ./report_binary write FILE | read FILE */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIGNATURE "CLRG"
#define SIGNATURE_SIZE 4
#define FORMAT_VERSION 1
#define NAME_SIZE 32
#define HEADER_SIZE 12                 /* signature 4, version 2, pad 2, count 4 */
#define RECORD_SIZE (NAME_SIZE + 4 + 8)
#define CHECKSUM_SIZE 4
#define MAX_RECORDS 100000

typedef struct {
    char    name[NAME_SIZE];
    int32_t quantity;
    int64_t revenue_cents;
} record_t;

typedef enum {
    READ_OK, READ_ERR_OPEN, READ_ERR_SHORT, READ_ERR_SIGNATURE,
    READ_ERR_VERSION, READ_ERR_COUNT, READ_ERR_CHECKSUM, READ_ERR_MEMORY
} read_status_t;

static const char *const STATUS_TEXT[] = {
    "ok", "cannot open", "file too short", "wrong signature",
    "unknown version", "impossible record count", "checksum does not match",
    "out of memory"
};

/* CRC-32 (the common zlib polynomial), bit by bit: slow but short. */
static uint32_t crc32_of(const unsigned char bytes[const], const size_t size)
{
    uint32_t crc = 0xFFFFFFFFu;

    for (size_t i = 0; i < size; i++) {
        crc ^= bytes[i];
        for (int bit = 0; bit < 8; bit++) {
            crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
        }
    }
    return ~crc;
}

/* Little-endian by hand: the file means the same on every machine. */
static void put_u16(unsigned char *const out, const uint16_t value)
{
    out[0] = (unsigned char)(value & 0xFFu);
    out[1] = (unsigned char)(value >> 8);
}

static void put_u32(unsigned char *const out, const uint32_t value)
{
    for (unsigned int i = 0; i < 4; i++) {
        out[i] = (unsigned char)((value >> (8 * i)) & 0xFFu);
    }
}

static void put_u64(unsigned char *const out, const uint64_t value)
{
    for (unsigned int i = 0; i < 8; i++) {
        out[i] = (unsigned char)((value >> (8 * i)) & 0xFFu);
    }
}

static uint32_t get_u32(const unsigned char in[const])
{
    return (uint32_t)in[0] | ((uint32_t)in[1] << 8) | ((uint32_t)in[2] << 16)
         | ((uint32_t)in[3] << 24);
}

static uint64_t get_u64(const unsigned char in[const])
{
    uint64_t value = 0;

    for (unsigned int i = 0; i < 8; i++) {
        value |= (uint64_t)in[i] << (8 * i);
    }
    return value;
}

static int write_report(const char path[const], const record_t records[const],
                        const size_t count)
{
    const size_t size = HEADER_SIZE + count * RECORD_SIZE + CHECKSUM_SIZE;
    unsigned char *const buffer = calloc(1, size);

    if (buffer == NULL) {
        return -1;
    }
    memcpy(buffer, SIGNATURE, SIGNATURE_SIZE);
    put_u16(buffer + 4, FORMAT_VERSION);
    put_u32(buffer + 8, (uint32_t)count);
    for (size_t i = 0; i < count; i++) {
        unsigned char *const at = buffer + HEADER_SIZE + i * RECORD_SIZE;

        memcpy(at, records[i].name, NAME_SIZE);
        put_u32(at + NAME_SIZE, (uint32_t)records[i].quantity);
        put_u64(at + NAME_SIZE + 4, (uint64_t)records[i].revenue_cents);
    }
    put_u32(buffer + size - CHECKSUM_SIZE, crc32_of(buffer, size - CHECKSUM_SIZE));

    FILE *const file = fopen(path, "wb");
    const int ok = file != NULL && fwrite(buffer, 1, size, file) == size;

    if (file != NULL && fclose(file) != 0) {
        free(buffer);
        return -1;
    }
    free(buffer);
    return ok ? 0 : -1;
}

/* Every check happens BEFORE the data is trusted. */
static read_status_t read_report(const char path[const], record_t **const out,
                                 size_t *const out_count)
{
    FILE *const file = fopen(path, "rb");
    if (file == NULL) {
        return READ_ERR_OPEN;
    }
    fseek(file, 0, SEEK_END);
    const long file_size = ftell(file);
    rewind(file);
    if (file_size < HEADER_SIZE + CHECKSUM_SIZE) {
        fclose(file);
        return READ_ERR_SHORT;
    }
    unsigned char *const buffer = malloc((size_t)file_size);
    if (buffer == NULL ||
        fread(buffer, 1, (size_t)file_size, file) != (size_t)file_size) {
        fclose(file);
        free(buffer);
        return READ_ERR_MEMORY;
    }
    fclose(file);

    read_status_t status = READ_OK;
    record_t *records = NULL;
    const size_t size = (size_t)file_size;
    const uint32_t count = get_u32(buffer + 8);

    if (memcmp(buffer, SIGNATURE, SIGNATURE_SIZE) != 0) {
        status = READ_ERR_SIGNATURE;
    } else if ((uint32_t)buffer[4] + ((uint32_t)buffer[5] << 8) != FORMAT_VERSION) {
        status = READ_ERR_VERSION;
    } else if (count > MAX_RECORDS ||
               size != HEADER_SIZE + (size_t)count * RECORD_SIZE + CHECKSUM_SIZE) {
        status = READ_ERR_COUNT;
    } else if (crc32_of(buffer, size - CHECKSUM_SIZE) !=
               get_u32(buffer + size - CHECKSUM_SIZE)) {
        status = READ_ERR_CHECKSUM;
    } else {
        records = calloc(count == 0 ? 1 : count, sizeof *records);
        if (records == NULL) {
            status = READ_ERR_MEMORY;
        }
    }
    if (status == READ_OK) {
        for (size_t i = 0; i < count; i++) {
            const unsigned char *const at = buffer + HEADER_SIZE + i * RECORD_SIZE;

            memcpy(records[i].name, at, NAME_SIZE);
            records[i].name[NAME_SIZE - 1] = '\0';   /* never trust a stop byte */
            records[i].quantity = (int32_t)get_u32(at + NAME_SIZE);
            records[i].revenue_cents = (int64_t)get_u64(at + NAME_SIZE + 4);
        }
        *out = records;
        *out_count = count;
    }
    free(buffer);
    return status;
}

int main(const int argc, const char *const argv[])
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s write|read FILE\n", argv[0]);
        return 1;
    }
    if (strcmp(argv[1], "write") == 0) {
        const record_t records[] = {
            {"croissant", 12, 4560}, {"latte", 5, 2250}, {"iced latte", 4, 2000}};

        return write_report(argv[2], records, 3) == 0 ? 0 : 1;
    }
    record_t *records = NULL;
    size_t count = 0;
    const read_status_t status = read_report(argv[2], &records, &count);

    if (status != READ_OK) {
        fprintf(stderr, "%s: refused (%s)\n", argv[2], STATUS_TEXT[status]);
        return 2;
    }
    for (size_t i = 0; i < count; i++) {
        printf("%-12s %4d %8lld\n", records[i].name, (int)records[i].quantity,
               (long long)records[i].revenue_cents);
    }
    free(records);
    return 0;
}
