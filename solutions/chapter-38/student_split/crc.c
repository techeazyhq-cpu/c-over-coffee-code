#include "crc.h"

#define CRC_POLYNOMIAL 0xEDB88320u
#define BITS_PER_BYTE 8

uint32_t crc32_update(const uint32_t start, const unsigned char data[],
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

uint32_t crc32(const unsigned char data[], const size_t size)
{
    return ~crc32_update(CRC_START, data, size);
}
