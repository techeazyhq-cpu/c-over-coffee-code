#include <stdio.h>
#include <string.h>

#include "int_tools.h"

/* Prints every 32-bit number of a file, one per line. The numbers are
   little-endian, or big-endian if "big" is given after the file name. */
int main(const int argc, char *const argv[])
{
    const int is_big = argc == 3 && strcmp(argv[2], "big") == 0;

    if (argc != 2 && !is_big) {
        fprintf(stderr, "usage: %s FILE [big]\n", argv[0]);
        return 2;
    }

    FILE *const file = fopen(argv[1], "rb");

    if (file == NULL) {
        perror(argv[1]);
        return 1;
    }

    unsigned char bytes[U32_SIZE];
    size_t got = fread(bytes, 1, sizeof bytes, file);

    while (got == sizeof bytes) {
        printf("%u\n", (unsigned)(is_big ? get_u32_big(bytes) : get_u32(bytes)));
        got = fread(bytes, 1, sizeof bytes, file);
    }

    const int failed = ferror(file);

    fclose(file);
    if (failed) {
        fprintf(stderr, "%s: read error\n", argv[1]);
        return 1;
    }
    if (got != 0) {                 /* 1 to 3 bytes were left over */
        fprintf(stderr, "%s: %zu stray byte(s) at the end, not a whole "
                "number\n", argv[1], got);
        return 1;
    }
    return 0;
}
