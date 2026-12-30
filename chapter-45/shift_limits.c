#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int parse_count(const char text[])
{
    return (int)strtol(text, NULL, 10);
}

int main(const int argc, const char *const argv[])
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s unsigned|signed|negative COUNT\n", argv[0]);
        return EXIT_FAILURE;
    }
    const int count = parse_count(argv[2]);

    if (strcmp(argv[1], "unsigned") == 0) {
        const unsigned int result = 1U << count;
        printf("1U << %d = %u\n", count, result);
    } else if (strcmp(argv[1], "signed") == 0) {
        const int result = 1 << count;
        printf("1 << %d = %d\n", count, result);
    } else {
        const int negative = -3;
        const int result = negative << count;
        printf("-3 << %d = %d\n", count, result);
    }
    return EXIT_SUCCESS;
}
