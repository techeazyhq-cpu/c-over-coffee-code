#include <stdio.h>

#define SAMPLE_PATH "bytes.bin"

static int count_with_char(const char path[])
{
    FILE *const file = fopen(path, "r");

    if (file == NULL) {
        return -1;
    }

    int count = 0;
    char letter;

    while ((letter = (char)fgetc(file)) != EOF) {
        count++;
    }
    fclose(file);
    return count;
}

static int count_with_int(const char path[])
{
    FILE *const file = fopen(path, "r");

    if (file == NULL) {
        return -1;
    }

    int count = 0;
    int letter;

    while ((letter = fgetc(file)) != EOF) {
        count++;
    }
    fclose(file);
    return count;
}

int main(void)
{
    printf("file has %d bytes\n", count_with_int(SAMPLE_PATH));
    printf("counted with char: %d\n", count_with_char(SAMPLE_PATH));
    printf("counted with int : %d\n", count_with_int(SAMPLE_PATH));
    return 0;
}
