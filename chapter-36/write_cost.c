#include <stdio.h>
#include <string.h>

#define LETTER_COUNT 20000
#define LETTERS_PER_LINE 50

static int choose_mode(const char name[])
{
    if (strcmp(name, "none") == 0) {
        return _IONBF;
    }
    if (strcmp(name, "line") == 0) {
        return _IOLBF;
    }
    return _IOFBF;
}

int main(const int argc, char *const argv[])
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s none|line|full file\n", argv[0]);
        return 2;
    }

    FILE *const file = fopen(argv[2], "w");

    if (file == NULL) {
        perror(argv[2]);
        return 1;
    }
    if (setvbuf(file, NULL, choose_mode(argv[1]), BUFSIZ) != 0) {
        fprintf(stderr, "setvbuf failed\n");
        return 1;
    }
    for (int count = 1; count <= LETTER_COUNT; count++) {
        const int letter = (count % LETTERS_PER_LINE == 0) ? '\n' : 'x';

        fputc(letter, file);
    }
    return fclose(file) == 0 ? 0 : 1;
}
