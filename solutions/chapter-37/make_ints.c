#include <stdio.h>
#include <stdlib.h>

#include "int_tools.h"

#define DECIMAL_BASE 10
#define MAX_COUNT 100000000L

/* Writes the numbers 1 to n as 4-byte little-endian values. */
int main(const int argc, char *const argv[])
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s FILE n\n", argv[0]);
        return 2;
    }

    char *end = NULL;
    const long count = strtol(argv[2], &end, DECIMAL_BASE);

    if (end == argv[2] || *end != '\0' || count < 0 || count > MAX_COUNT) {
        fprintf(stderr, "n must be a whole number from 0 to %ld\n", MAX_COUNT);
        return 2;
    }

    FILE *const file = fopen(argv[1], "wb");

    if (file == NULL) {
        perror(argv[1]);
        return 1;
    }

    unsigned char bytes[U32_SIZE];
    int ok = 1;

    for (long number = 1; ok && number <= count; number++) {
        put_u32(bytes, (uint32_t)number);
        ok = fwrite(bytes, 1, sizeof bytes, file) == sizeof bytes;
    }
    ok = (fclose(file) == 0) && ok;
    if (!ok) {
        fprintf(stderr, "%s: write error\n", argv[1]);
        return 1;
    }
    printf("wrote %ld numbers (%ld bytes) to %s\n", count, count * U32_SIZE,
           argv[1]);
    return 0;
}
