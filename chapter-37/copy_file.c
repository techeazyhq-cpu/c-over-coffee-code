#include <stdio.h>
#include <string.h>

#define BLOCK_SIZE 4096

/* One byte at a time: simple, and slow. */
static int copy_bytes(FILE *const from, FILE *const to)
{
    int letter = 0;

    while ((letter = fgetc(from)) != EOF) {
        if (fputc(letter, to) == EOF) {
            return 1;
        }
    }
    return ferror(from) != 0;
}

/* One block at a time. A short read is the end, or an error. */
static int copy_blocks(FILE *const from, FILE *const to)
{
    unsigned char block[BLOCK_SIZE];
    size_t items = 0;

    while ((items = fread(block, 1, sizeof block, from)) > 0) {
        if (fwrite(block, 1, items, to) != items) {
            return 1;
        }
    }
    return ferror(from) != 0;
}

int main(const int argc, char *const argv[])
{
    if (argc != 4 ||
        (strcmp(argv[1], "bytes") != 0 && strcmp(argv[1], "blocks") != 0)) {
        fprintf(stderr, "usage: %s bytes|blocks SOURCE DESTINATION\n",
                argv[0]);
        return 2;
    }

    FILE *const from = fopen(argv[2], "rb");

    if (from == NULL) {
        perror(argv[2]);
        return 1;
    }

    FILE *const to = fopen(argv[3], "wb");

    if (to == NULL) {
        perror(argv[3]);
        fclose(from);
        return 1;
    }

    int failed = strcmp(argv[1], "bytes") == 0 ? copy_bytes(from, to)
                                               : copy_blocks(from, to);

    fclose(from);
    if (fclose(to) != 0) {
        failed = 1;
    }
    if (failed != 0) {
        fprintf(stderr, "copy failed\n");
        return 1;
    }
    return 0;
}
