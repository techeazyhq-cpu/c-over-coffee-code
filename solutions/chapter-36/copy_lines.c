#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define LINE_SIZE 64

/* Copies src to dst with fgets and fputs. Returns the number of lines,
   or -1 if something failed. A long line arrives in several pieces. */
static long copy_lines(FILE *const src, FILE *const dst)
{
    char piece[LINE_SIZE];
    long line_count = 0;
    bool line_is_open = false;

    while (fgets(piece, sizeof piece, src) != NULL) {
        if (fputs(piece, dst) == EOF) {
            return -1;
        }
        line_is_open = piece[strlen(piece) - 1] != '\n';
        if (!line_is_open) {
            line_count++;
        }
    }
    if (ferror(src)) {
        return -1;
    }
    return line_is_open ? line_count + 1 : line_count;
}

int main(const int argc, char *const argv[])
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s src dst\n", argv[0]);
        return 2;
    }

    FILE *const src = fopen(argv[1], "r");

    if (src == NULL) {
        perror(argv[1]);
        return 1;
    }

    FILE *const dst = fopen(argv[2], "w");

    if (dst == NULL) {
        perror(argv[2]);
        fclose(src);
        return 1;
    }

    const long lines = copy_lines(src, dst);
    const bool closed_ok = fclose(dst) == 0;

    fclose(src);
    if (lines < 0 || !closed_ok) {
        fprintf(stderr, "copy failed\n");
        return 1;
    }
    printf("%ld lines copied\n", lines);
    return 0;
}
