#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_SIZE 256
#define PART_NAME_SIZE 32
#define DECIMAL_BASE 10

static FILE *open_part(const int number)
{
    char name[PART_NAME_SIZE];

    snprintf(name, sizeof name, "part_%d.txt", number);
    return fopen(name, "w");
}

int main(const int argc, char *const argv[])
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s file lines_per_part\n", argv[0]);
        return 2;
    }

    const long lines_per_part = strtol(argv[2], NULL, DECIMAL_BASE);

    if (lines_per_part < 1) {
        fprintf(stderr, "lines_per_part must be 1 or more\n");
        return 2;
    }

    FILE *const src = fopen(argv[1], "r");

    if (src == NULL) {
        perror(argv[1]);
        return 1;
    }

    FILE *part = NULL;
    int part_number = 0;
    long lines_in_part = 0;
    bool ok = true;
    bool line_is_open = false;
    char piece[LINE_SIZE];

    while (ok && fgets(piece, sizeof piece, src) != NULL) {
        if (!line_is_open && (part == NULL || lines_in_part == lines_per_part)) {
            if (part != NULL) {
                ok = fclose(part) == 0;
            }
            part_number++;
            part = open_part(part_number);
            lines_in_part = 0;
            ok = ok && part != NULL;
        }
        if (!ok) {
            break;
        }
        ok = fputs(piece, part) != EOF;
        line_is_open = piece[strlen(piece) - 1] != '\n';
        if (!line_is_open) {
            lines_in_part++;
        }
    }
    ok = ok && !ferror(src);
    if (part != NULL) {
        ok = (fclose(part) == 0) && ok;
    }
    fclose(src);
    if (!ok) {
        fprintf(stderr, "split failed\n");
        return 1;
    }
    printf("%d part(s) written\n", part_number);
    return 0;
}
