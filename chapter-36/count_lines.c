#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define LINE_SIZE 16

/* Counts the newline characters, so a long line is still one line. */
static int count_lines(FILE *const file)
{
    char chunk[LINE_SIZE];
    int line_count = 0;
    bool line_is_open = false;

    while (fgets(chunk, sizeof chunk, file) != NULL) {
        line_is_open = true;
        if (strchr(chunk, '\n') != NULL) {
            line_count++;
            line_is_open = false;
        }
    }
    if (line_is_open) {
        line_count++;
    }
    return line_count;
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
    printf("%d lines\n", count_lines(file));
    fclose(file);
    return 0;
}
