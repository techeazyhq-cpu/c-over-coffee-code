#ifndef BYTES_H
#define BYTES_H

#include <stdint.h>

/* Numbers as bytes, least significant byte first, on any machine. */
void put_u16(unsigned char bytes[], const uint16_t value);
void put_u32(unsigned char bytes[], const uint32_t value);
uint16_t get_u16(const unsigned char bytes[]);
uint32_t get_u32(const unsigned char bytes[]);

#endif
