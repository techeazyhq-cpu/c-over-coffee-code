#include <stdalign.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 16
#define LAST_OFFSET 12

static uint32_t read_word_cast(const unsigned char buffer[], const size_t offset)
{
    return *(const uint32_t *)(buffer + offset);
}

static uint32_t read_word_copy(const unsigned char buffer[], const size_t offset)
{
    uint32_t word;

    memcpy(&word, buffer + offset, sizeof word);
    return word;
}

int main(const int argc, const char *const argv[])
{
    alignas(uint32_t) unsigned char buffer[BUFFER_SIZE];

    for (unsigned char index = 0; index < BUFFER_SIZE; index++) {
        buffer[index] = index;
    }
    /* One offset from the command line, or all of them. UBSan reports each
       source line only once, so run one offset at a time to see them all. */
    const size_t first = argc == 2 ? (size_t)strtoul(argv[1], NULL, 10) : 0;
    const size_t last = argc == 2 ? first : LAST_OFFSET;

    for (size_t offset = first; offset <= last; offset++) {
        printf("offset %2zu  copy 0x%08x  cast 0x%08x\n", offset,
               (unsigned)read_word_copy(buffer, offset),
               (unsigned)read_word_cast(buffer, offset));
    }
    return 0;
}
