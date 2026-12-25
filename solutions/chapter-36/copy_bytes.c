#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define BLOCK_SIZE 4096

static bool copy_with_chars(FILE *const src, FILE *const dst)
{
    int letter = fgetc(src);

    while (letter != EOF) {
        if (fputc(letter, dst) == EOF) {
            return false;
        }
        letter = fgetc(src);
    }
    return !ferror(src);
}

static bool copy_with_blocks(FILE *const src, FILE *const dst)
{
    unsigned char block[BLOCK_SIZE];
    size_t got = fread(block, 1, sizeof block, src);

    while (got > 0) {
        if (fwrite(block, 1, got, dst) != got) {
            return false;
        }
        got = fread(block, 1, sizeof block, src);
    }
    return !ferror(src);
}

int main(const int argc, char *const argv[])
{
    if (argc != 4 || (strcmp(argv[1], "char") != 0
                      && strcmp(argv[1], "block") != 0)) {
        fprintf(stderr, "usage: %s char|block src dst\n", argv[0]);
        return 2;
    }

    FILE *const src = fopen(argv[2], "rb");
    FILE *const dst = (src != NULL) ? fopen(argv[3], "wb") : NULL;

    if (src == NULL || dst == NULL) {
        perror(src == NULL ? argv[2] : argv[3]);
        if (src != NULL) {
            fclose(src);
        }
        return 1;
    }

    const bool copied = (strcmp(argv[1], "char") == 0)
                            ? copy_with_chars(src, dst)
                            : copy_with_blocks(src, dst);
    const bool closed_ok = fclose(dst) == 0;

    fclose(src);
    if (!copied || !closed_ok) {
        fprintf(stderr, "copy failed\n");
        return 1;
    }
    return 0;
}
