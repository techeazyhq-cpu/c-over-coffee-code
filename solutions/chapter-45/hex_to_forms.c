#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "bit_ops.h"

#define HEX_BASE 16
#define GROUP_BITS 4U

static void print_binary(const uint32_t value)
{
    for (int index = (int)WORD_BITS - 1; index >= 0; index--) {
        putchar(test_bit(value, (unsigned int)index) ? '1' : '0');
        if (index % (int)GROUP_BITS == 0 && index != 0) {
            putchar(' ');
        }
    }
}

int main(const int argc, const char *const argv[])
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s HEX_NUMBER\n", argv[0]);
        return EXIT_FAILURE;
    }
    char *end = NULL;

    errno = 0;
    const unsigned long parsed = strtoul(argv[1], &end, HEX_BASE);

    if (end == argv[1] || *end != '\0') {
        fprintf(stderr, "'%s' is not a hex number\n", argv[1]);
        return EXIT_FAILURE;
    }
    if (errno == ERANGE || parsed > UINT32_MAX) {
        fprintf(stderr, "'%s' does not fit in 32 bits\n", argv[1]);
        return EXIT_FAILURE;
    }
    const uint32_t value = (uint32_t)parsed;

    printf("hex     0x%X\n", value);
    printf("binary  ");
    print_binary(value);
    printf("\noctal   0%o\n", value);
    printf("decimal %u\n", value);
    return EXIT_SUCCESS;
}
