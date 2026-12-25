#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "parse_args.h"

int main(const int argc, char *const argv[])
{
    int quiet = 0;
    int verbose = 0;
    int option = 0;

    while ((option = getopt(argc, argv, "qv")) != -1) {
        if (option == 'q') {
            quiet = 1;
        } else if (option == 'v') {
            verbose = 1;
        } else {
            fprintf(stderr, "usage: %s [-q] [-v] number [number ...]\n", argv[0]);
            return EXIT_FAILURE;
        }
    }
    if (optind >= argc) {
        fprintf(stderr, "usage: %s [-q] [-v] number [number ...]\n", argv[0]);
        return EXIT_FAILURE;
    }

    long total = 0;

    for (int i = optind; i < argc; i++) {
        long number = 0;

        if (!parse_long(argv[i], &number)) {
            fprintf(stderr, "%s: \"%s\" is not a whole number\n", argv[0], argv[i]);
            return EXIT_FAILURE;
        }
        total += number;
        if (verbose) {
            printf("adding %ld, total so far %ld\n", number, total);
        }
    }
    printf(quiet ? "%ld\n" : "Total: %ld\n", total);
    return EXIT_SUCCESS;
}
