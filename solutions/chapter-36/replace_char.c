#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main(const int argc, char *const argv[])
{
    if (argc != 5 || strlen(argv[2]) != 1 || strlen(argv[3]) != 1) {
        fprintf(stderr, "usage: %s file old new out\n", argv[0]);
        fprintf(stderr, "       old and new are single letters\n");
        return 2;
    }

    const char old_letter = argv[2][0];
    const char new_letter = argv[3][0];
    FILE *const src = fopen(argv[1], "rb");

    if (src == NULL) {
        perror(argv[1]);
        return 1;
    }

    FILE *const dst = fopen(argv[4], "wb");

    if (dst == NULL) {
        perror(argv[4]);
        fclose(src);
        return 1;
    }

    long changed = 0;
    bool ok = true;
    int letter = fgetc(src);

    while (ok && letter != EOF) {
        if (letter == (unsigned char)old_letter) {
            letter = (unsigned char)new_letter;
            changed++;
        }
        ok = fputc(letter, dst) != EOF;
        letter = fgetc(src);
    }
    ok = ok && !ferror(src);
    ok = (fclose(dst) == 0) && ok;
    fclose(src);
    if (!ok) {
        fprintf(stderr, "copy failed\n");
        return 1;
    }
    printf("%ld letters replaced\n", changed);
    return 0;
}
