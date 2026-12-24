#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define CRC_START 0xFFFFFFFFu
#define CRC_POLYNOMIAL 0xEDB88320u
#define BITS_PER_BYTE 8
#define KNOWN_ANSWER 0xCBF43926u

/* Mixes size more bytes into a running checksum. */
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

static uint32_t crc32(const unsigned char data[], const size_t size)
{
    return ~crc32_update(CRC_START, data, size);
}

int main(void)
{
    const char text[] = "123456789";
    const char changed[] = "123456788";

    printf("crc32(\"%s\") = 0x%08x (the published answer is 0x%08x)\n", text,
           (unsigned)crc32((const unsigned char *)text, strlen(text)),
           (unsigned)KNOWN_ANSWER);
    printf("crc32(\"%s\") = 0x%08x\n", changed,
           (unsigned)crc32((const unsigned char *)changed, strlen(changed)));
    return 0;
}
