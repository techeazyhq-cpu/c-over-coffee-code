#include <stdio.h>
#include <stdlib.h>

#include "parse_args.h"

#define MAX_START 1000

int main(const int argc, char *const argv[])
{
    long start = 0;

    if (argc != 2 || !parse_long(argv[1], &start) || start < 0 || start > MAX_START) {
        fprintf(stderr, "usage: %s number (0 to %d)\n", argv[0], MAX_START);
        return EXIT_FAILURE;
    }
    for (long number = start; number >= 0; number--) {
        printf("%ld\n", number);
    }
    return EXIT_SUCCESS;
}
