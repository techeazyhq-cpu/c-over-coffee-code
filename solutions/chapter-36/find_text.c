#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define LINE_SIZE 256

int main(const int argc, char *const argv[])
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s file word\n", argv[0]);
        return 2;
    }

    FILE *const file = fopen(argv[1], "r");

    if (file == NULL) {
        perror(argv[1]);
        return 1;
    }

    /* A line longer than LINE_SIZE - 1 letters arrives in pieces. Each piece
       is searched on its own, so a word that is cut in two is missed. */
    char piece[LINE_SIZE];
    long line_number = 0;
    long matches = 0;
    bool at_line_start = true;

    while (fgets(piece, sizeof piece, file) != NULL) {
        if (at_line_start) {
            line_number++;
        }
        at_line_start = strchr(piece, '\n') != NULL;
        if (strstr(piece, argv[2]) != NULL) {
            matches++;
            printf("%ld: %s", line_number, piece);
            if (!at_line_start) {
                putchar('\n');
            }
        }
    }
    fclose(file);
    fprintf(stderr, "%ld matching line(s)\n", matches);
    return matches > 0 ? 0 : 1;
}
