#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_SIZE 64
#define DECIMAL_BASE 10

/* Parses a whole line as one number: spaces around it are allowed. */
static bool parse_line(const char line[], long *const number)
{
    char *end = NULL;

    errno = 0;
    *number = strtol(line, &end, DECIMAL_BASE);
    if (end == line || errno != 0) {
        return false;
    }
    while (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r') {
        end++;
    }
    return *end == '\0';
}

int main(const int argc, char *const argv[])
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s file\n", argv[0]);
        return 2;
    }

    FILE *const file = fopen(argv[1], "r");

    if (file == NULL) {
        perror(argv[1]);
        return 1;
    }

    char line[LINE_SIZE];
    long line_number = 0;
    long good = 0;
    long bad = 0;
    long sum = 0;
    bool at_line_start = true;

    while (fgets(line, sizeof line, file) != NULL) {
        const bool is_start = at_line_start;
        const bool fits = strchr(line, '\n') != NULL || feof(file);

        at_line_start = strchr(line, '\n') != NULL;
        if (!is_start) {
            continue;                      /* the rest of a too-long line */
        }
        line_number++;

        long number = 0;

        if (!fits || !parse_line(line, &number)) {
            fprintf(stderr, "line %ld skipped: not a number\n", line_number);
            bad++;
            continue;
        }
        sum += number;
        good++;
    }
    fclose(file);
    if (good == 0) {
        printf("no numbers found (%ld bad lines)\n", bad);
        return 1;
    }
    printf("numbers: %ld  sum: %ld  average: %.2f  bad lines: %ld\n", good,
           sum, (double)sum / (double)good, bad);
    return 0;
}
