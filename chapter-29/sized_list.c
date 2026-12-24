#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_SIZE 64

/* Reads one whole number from a line of input. Returns 1 on success. */
static int read_int(const char prompt[], int *const result)
{
    char line[LINE_SIZE];

    printf("%s", prompt);
    if (fgets(line, sizeof line, stdin) == NULL) {
        return 0;
    }

    char *end = NULL;

    errno = 0;
    const long value = strtol(line, &end, 10);

    if (end == line || errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        return 0;
    }
    *result = (int)value;
    return 1;
}

int main(void)
{
    int count = 0;

    if (!read_int("How many prices? ", &count) || count <= 0) {
        fprintf(stderr, "Please give a number above zero.\n");
        return 1;
    }

    int *const prices = malloc((size_t)count * sizeof *prices);

    if (prices == NULL) {
        fprintf(stderr, "Not enough memory for %d prices.\n", count);
        return 1;
    }

    for (int index = 0; index < count; index++) {
        if (!read_int("price: ", &prices[index])) {
            fprintf(stderr, "That was not a number.\n");
            free(prices);
            return 1;
        }
    }

    long total = 0;

    for (int index = 0; index < count; index++) {
        total += prices[index];
    }
    printf("total %ld, average %.2f\n", total, (double)total / count);

    free(prices);
    return 0;
}
