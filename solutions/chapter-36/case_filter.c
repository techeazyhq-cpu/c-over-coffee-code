#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(const int argc, char *const argv[])
{
    if (argc != 2 || (strcmp(argv[1], "upper") != 0
                      && strcmp(argv[1], "lower") != 0)) {
        fprintf(stderr, "usage: %s upper|lower\n", argv[0]);
        return 2;
    }

    const int make_upper = strcmp(argv[1], "upper") == 0;
    int letter = fgetc(stdin);

    while (letter != EOF) {
        fputc(make_upper ? toupper(letter) : tolower(letter), stdout);
        letter = fgetc(stdin);
    }
    return 0;
}
