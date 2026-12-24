#include <stdalign.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define BUFFER_SIZE 8

/* WRONG: pretends that buffer + offset is a properly placed uint32_t. */
static uint32_t read_word_cast(const unsigned char buffer[],
                               const size_t offset)
{
    return *(const uint32_t *)(buffer + offset);
}

/* RIGHT: copy four bytes into a real uint32_t. The compiler knows how. */
static uint32_t read_word_copy(const unsigned char buffer[],
                               const size_t offset)
{
    uint32_t word;

    memcpy(&word, buffer + offset, sizeof word);
    return word;
}

int main(void)
{
    alignas(uint32_t) const unsigned char buffer[BUFFER_SIZE] =
        {1, 2, 3, 4, 5, 6, 7, 8};

    printf("copy at 0: 0x%08x\n", (unsigned)read_word_copy(buffer, 0));
    printf("copy at 1: 0x%08x\n", (unsigned)read_word_copy(buffer, 1));
    printf("cast at 0: 0x%08x\n", (unsigned)read_word_cast(buffer, 0));
    printf("cast at 1: 0x%08x\n", (unsigned)read_word_cast(buffer, 1));
    return 0;
}
