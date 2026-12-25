#ifndef CRC_H
#define CRC_H

#include <stddef.h>
#include <stdint.h>

#define CRC_START 0xFFFFFFFFu

/* Mixes size more bytes into a running checksum (start with CRC_START).
   The final answer is the bitwise complement of the last running value. */
uint32_t crc32_update(const uint32_t start, const unsigned char data[],
                      const size_t size);

/* The CRC-32 of a whole block of bytes. */
uint32_t crc32(const unsigned char data[], const size_t size);

#endif
