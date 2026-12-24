#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define DECIMAL_BASE 10

/* Turns text into a long. Returns 1 on success, 0 on bad or huge input. */
static int parse_long(const char *const text, long *const result)
{
    char *end = NULL;

    errno = 0;
    const long value = strtol(text, &end, DECIMAL_BASE);

    if (end == text || *end != '\0' || errno == ERANGE) {
        return 0;
    }
    *result = value;
    return 1;
}

int main(const int argc, char *const argv[])
{
    if (argc < 2) {
        fprintf(stderr, "usage: %s number [number ...]\n", argv[0]);
        return EXIT_FAILURE;
    }

    long total = 0;

    for (int i = 1; i < argc; i++) {
        long number = 0;

        if (!parse_long(argv[i], &number)) {
            fprintf(stderr, "%s: \"%s\" is not a whole number\n",
                    argv[0], argv[i]);
            return EXIT_FAILURE;
        }
        if ((number > 0 && total > LONG_MAX - number) ||
            (number < 0 && total < LONG_MIN - number)) {
            fprintf(stderr, "%s: the total is too big\n", argv[0]);
            return EXIT_FAILURE;
        }
        total += number;
    }
    printf("Total: %ld\n", total);
    return EXIT_SUCCESS;
}
