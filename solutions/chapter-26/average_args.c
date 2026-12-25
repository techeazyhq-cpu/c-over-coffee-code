#include <stdio.h>
#include <stdlib.h>

#include "parse_args.h"

int main(const int argc, char *const argv[])
{
    if (argc < 2) {
        fprintf(stderr, "usage: %s number [number ...]\n", argv[0]);
        return EXIT_FAILURE;
    }
    double total = 0.0;

    for (int i = 1; i < argc; i++) {
        double number = 0.0;

        if (!parse_double(argv[i], &number)) {
            fprintf(stderr, "%s: \"%s\" is not a number\n", argv[0], argv[i]);
            return EXIT_FAILURE;
        }
        total += number;
    }
    printf("Average: %.2f\n", total / (argc - 1));
    return EXIT_SUCCESS;
}
