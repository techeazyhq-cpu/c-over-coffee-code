#include <stdio.h>

#define COUNT 5
#define PATH "ints.bin"

int main(void)
{
    const int cups[COUNT] = {2, 1, 3, 12, 100};
    int again[COUNT] = {0};

    FILE *const out = fopen(PATH, "wb");

    if (out == NULL) {
        perror(PATH);
        return 1;
    }

    const size_t written = fwrite(cups, sizeof cups[0], COUNT, out);

    if (fclose(out) != 0 || written != COUNT) {
        fprintf(stderr, "could not save %s\n", PATH);
        return 1;
    }

    FILE *const in = fopen(PATH, "rb");

    if (in == NULL) {
        perror(PATH);
        return 1;
    }

    const size_t items = fread(again, sizeof again[0], COUNT, in);

    fclose(in);
    printf("wrote %zu items, read %zu items\n", written, items);
    for (size_t i = 0; i < items; i++) {
        printf("again[%zu] = %d\n", i, again[i]);
    }
    return 0;
}
