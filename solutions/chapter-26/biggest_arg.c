#include <stdio.h>
#include <stdlib.h>

#include "parse_args.h"

/* With no numbers there is no biggest one, so we print usage and fail. */
int main(const int argc, char *const argv[])
{
    if (argc < 2) {
        fprintf(stderr, "usage: %s number [number ...]\n", argv[0]);
        return EXIT_FAILURE;
    }
    long biggest = 0;

    for (int i = 1; i < argc; i++) {
        long number = 0;

        if (!parse_long(argv[i], &number)) {
            fprintf(stderr, "%s: \"%s\" is not a whole number\n", argv[0], argv[i]);
            return EXIT_FAILURE;
        }
        if (i == 1 || number > biggest) {
            biggest = number;
        }
    }
    printf("Biggest: %ld\n", biggest);
    return EXIT_SUCCESS;
}
