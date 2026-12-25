#include <stdio.h>

int main(const int argc, char *const argv[])
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s a b\n", argv[0]);
        return 2;
    }

    FILE *const first = fopen(argv[1], "rb");

    if (first == NULL) {
        perror(argv[1]);
        return 2;
    }

    FILE *const second = fopen(argv[2], "rb");

    if (second == NULL) {
        perror(argv[2]);
        fclose(first);
        return 2;
    }

    long position = 0;
    int a = fgetc(first);
    int b = fgetc(second);

    while (a != EOF && a == b) {
        position++;
        a = fgetc(first);
        b = fgetc(second);
    }

    const int failed = ferror(first) || ferror(second);

    fclose(first);
    fclose(second);
    if (failed) {
        fprintf(stderr, "read error\n");
        return 2;
    }
    if (a == EOF && b == EOF) {
        printf("the files are the same\n");
        return 0;
    }
    if (a == EOF || b == EOF) {
        printf("%s ends at byte %ld: it is a prefix of the other\n",
               a == EOF ? argv[1] : argv[2], position);
    } else {
        printf("first difference at byte %ld (0 is the first)\n", position);
    }
    return 1;
}
