#include <stdio.h>
#include <stdlib.h>

#define DECIMAL_BASE 10
#define BITS_PER_BYTE 8

static int parse_number(const char text[], const long high, long *const number)
{
    char *end = NULL;

    *number = strtol(text, &end, DECIMAL_BASE);
    return end != text && *end == '\0' && *number >= 0 && *number <= high;
}

/* Flips one bit of one byte of a file, in place. */
int main(const int argc, char *const argv[])
{
    long offset = 0;
    long bit = 0;

    if ((argc != 3 && argc != 4) || !parse_number(argv[2], 1L << 30, &offset) ||
        (argc == 4 && !parse_number(argv[3], BITS_PER_BYTE - 1, &bit))) {
        fprintf(stderr, "usage: %s FILE OFFSET [BIT 0-7]\n", argv[0]);
        return 2;
    }

    FILE *const file = fopen(argv[1], "r+b");

    if (file == NULL) {
        perror(argv[1]);
        return 1;
    }

    const int letter = (fseek(file, offset, SEEK_SET) == 0) ? fgetc(file) : EOF;

    if (letter == EOF) {
        fprintf(stderr, "%s: offset %ld is outside the file\n", argv[1], offset);
        fclose(file);
        return 1;
    }

    const int flipped = letter ^ (1 << bit);

    if (fseek(file, offset, SEEK_SET) != 0 || fputc(flipped, file) == EOF ||
        fclose(file) != 0) {
        perror(argv[1]);
        return 1;
    }
    return 0;
}
