#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define BLOCK_SIZE 4096
#define CRC_START 0xFFFFFFFFu
#define CRC_POLYNOMIAL 0xEDB88320u
#define BITS_PER_BYTE 8

static uint32_t crc32_update(const uint32_t start, const unsigned char data[],
                             const size_t size)
{
    uint32_t crc = start;

    for (size_t i = 0; i < size; i++) {
        crc ^= data[i];
        for (int bit = 0; bit < BITS_PER_BYTE; bit++) {
            const uint32_t lowest = crc & 1u;

            crc >>= 1;
            if (lowest != 0) {
                crc ^= CRC_POLYNOMIAL;
            }
        }
    }
    return crc;
}

/* CRC-32 of a whole file, block by block. Returns false on error. */
static bool file_crc(const char path[], uint32_t *const crc)
{
    FILE *const file = fopen(path, "rb");

    if (file == NULL) {
        return false;
    }

    unsigned char block[BLOCK_SIZE];
    uint32_t running = CRC_START;
    size_t got = fread(block, 1, sizeof block, file);

    while (got > 0) {
        running = crc32_update(running, block, got);
        got = fread(block, 1, sizeof block, file);
    }

    const bool ok = !ferror(file);

    fclose(file);
    *crc = ~running;
    return ok;
}

/* Copies src to dst; the CRC of src is worked out while copying. */
static bool copy_and_checksum(const char src_path[], const char dst_path[],
                              uint32_t *const crc)
{
    FILE *const src = fopen(src_path, "rb");

    if (src == NULL) {
        return false;
    }

    FILE *const dst = fopen(dst_path, "wb");

    if (dst == NULL) {
        fclose(src);
        return false;
    }

    unsigned char block[BLOCK_SIZE];
    uint32_t running = CRC_START;
    bool ok = true;
    size_t got = fread(block, 1, sizeof block, src);

    while (ok && got > 0) {
        running = crc32_update(running, block, got);
        ok = fwrite(block, 1, got, dst) == got;
        got = fread(block, 1, sizeof block, src);
    }
    ok = ok && !ferror(src);
    ok = (fclose(dst) == 0) && ok;
    fclose(src);
    *crc = ~running;
    return ok;
}

int main(const int argc, char *const argv[])
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s SRC DST\n", argv[0]);
        return 2;
    }

    uint32_t source_crc = 0;
    uint32_t copy_crc = 0;

    if (!copy_and_checksum(argv[1], argv[2], &source_crc) ||
        !file_crc(argv[2], &copy_crc)) {
        perror("copy_with_check");
        return 1;
    }
    printf("source: %08x\ncopy:   %08x\n", (unsigned)source_crc,
           (unsigned)copy_crc);
    if (source_crc != copy_crc) {
        fprintf(stderr, "the copy is different from the source!\n");
        return 1;
    }
    printf("the copy is identical\n");
    return 0;
}
