#include <stdio.h>

#define SHOP_PATH "shop.txt"

static long file_size(const char path[])
{
    FILE *const file = fopen(path, "r");

    if (file == NULL) {
        return -1;
    }
    fseek(file, 0, SEEK_END);

    const long size = ftell(file);

    fclose(file);
    return size;
}

static void try_mode(const char mode[])
{
    FILE *const file = fopen(SHOP_PATH, mode);

    if (file == NULL) {
        printf("mode \"%s\": fopen failed\n", mode);
        return;
    }
    fputs("new\n", file);
    fclose(file);
    printf("mode \"%s\": file is now %ld bytes\n", mode, file_size(SHOP_PATH));
}

int main(void)
{
    FILE *const file = fopen(SHOP_PATH, "w");

    if (file == NULL) {
        perror(SHOP_PATH);
        return 1;
    }
    fputs("one two three four five\n", file);
    fclose(file);
    printf("start         : file is %ld bytes\n", file_size(SHOP_PATH));

    try_mode("a");
    try_mode("wx");
    try_mode("w");
    return 0;
}
