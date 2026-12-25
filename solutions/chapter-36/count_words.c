#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>

int main(const int argc, char *const argv[])
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s file\n", argv[0]);
        return 2;
    }

    FILE *const file = fopen(argv[1], "rb");

    if (file == NULL) {
        perror(argv[1]);
        return 1;
    }

    long lines = 0;
    long words = 0;
    long bytes = 0;
    bool in_word = false;
    int letter = fgetc(file);

    while (letter != EOF) {
        bytes++;
        if (letter == '\n') {
            lines++;
        }
        if (isspace(letter)) {
            in_word = false;
        } else if (!in_word) {
            in_word = true;
            words++;
        }
        letter = fgetc(file);
    }
    if (ferror(file)) {
        perror(argv[1]);
        fclose(file);
        return 1;
    }
    fclose(file);
    printf("%7ld %7ld %7ld %s\n", lines, words, bytes, argv[1]);
    return 0;
}
