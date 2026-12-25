#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define LINE_SIZE 256

int main(const int argc, char *const argv[])
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s file\n", argv[0]);
        return 2;
    }

    FILE *const file = fopen(argv[1], "r");

    if (file == NULL) {
        fprintf(stderr, "%s: cannot open '%s': ", argv[0], argv[1]);
        perror(NULL);
        return 1;
    }

    char piece[LINE_SIZE];
    long line_number = 0;
    bool at_line_start = true;

    while (fgets(piece, sizeof piece, file) != NULL) {
        if (at_line_start) {
            line_number++;
            printf("%3ld: ", line_number);
        }
        fputs(piece, stdout);
        at_line_start = piece[strlen(piece) - 1] == '\n';
    }
    if (!at_line_start) {
        putchar('\n');
    }
    fclose(file);
    return 0;
}
