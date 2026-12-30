#include <stdio.h>
#include <stdlib.h>

#include "bit_ops.h"

int main(const int argc, const char *const argv[])
{
    const unsigned int index =
        argc > 1 ? (unsigned int)strtoul(argv[1], NULL, 10) : WORD_BITS;
    const uint32_t result = set_bit(0, index);

    printf("set_bit(0, %u) = 0x%08X\n", index, result);
    return 0;
}
