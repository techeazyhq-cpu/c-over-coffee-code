#include <stdint.h>
#include <stdio.h>

#define TEXT_PATH "number.txt"
#define BINARY_PATH "number.bin"

static int write_text(const int32_t number)
{
    FILE *const file = fopen(TEXT_PATH, "w");

    if (file == NULL) {
        return 1;
    }
    fprintf(file, "%d\n", (int)number);
    return fclose(file) != 0;
}

static int write_binary(const int32_t number)
{
    FILE *const file = fopen(BINARY_PATH, "wb");

    if (file == NULL) {
        return 1;
    }

    const size_t written = fwrite(&number, sizeof number, 1, file);

    return (fclose(file) != 0) || written != 1;
}

int main(void)
{
    const int32_t number = 12345678;

    if (write_text(number) != 0 || write_binary(number) != 0) {
        perror("text_vs_binary");
        return 1;
    }
    printf("The number %d was written two ways.\n", (int)number);
    return 0;
}
