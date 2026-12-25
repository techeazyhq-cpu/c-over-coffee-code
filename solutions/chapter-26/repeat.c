#include <stdio.h>
#include <stdlib.h>

#include "parse_args.h"

#define MIN_COUNT 1
#define MAX_COUNT 50

int main(const int argc, char *const argv[])
{
    long count = 0;

    if (argc != 3 || !parse_long(argv[1], &count) || count < MIN_COUNT
        || count > MAX_COUNT) {
        fprintf(stderr, "usage: %s count word (count from %d to %d)\n", argv[0],
                MIN_COUNT, MAX_COUNT);
        return EXIT_FAILURE;
    }
    for (long i = 0; i < count; i++) {
        printf("%s\n", argv[2]);
    }
    return EXIT_SUCCESS;
}
