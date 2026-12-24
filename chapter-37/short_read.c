#include <stdio.h>

#define PATH "ints.bin"
#define COUNT 8

int main(void)
{
    int values[COUNT] = {0};
    FILE *const file = fopen(PATH, "rb");

    if (file == NULL) {
        perror(PATH);
        return 1;
    }

    /* ints.bin holds 5 ints, which is 20 bytes. Ask for 8 ints. */
    const size_t whole_ints = fread(values, sizeof values[0], COUNT, file);

    printf("size = sizeof(int), count = %d -> returned %zu\n", COUNT,
           whole_ints);
    printf("  feof = %d, ferror = %d\n", feof(file) != 0, ferror(file) != 0);

    rewind(file);

    /* The same request in bytes: size 1, count = 8 ints worth of bytes. */
    const size_t bytes = fread(values, 1, sizeof values, file);

    printf("size = 1, count = %zu -> returned %zu\n", sizeof values, bytes);
    fclose(file);
    return 0;
}
