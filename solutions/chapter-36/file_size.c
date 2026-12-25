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
    if (fseek(file, 0, SEEK_END) != 0) {
        perror("fseek");
        fclose(file);
        return 1;
    }

    const long size = ftell(file);

    fclose(file);
    if (size < 0) {
        perror("ftell");
        return 1;
    }
    printf("%ld bytes\n", size);
    return 0;
}
