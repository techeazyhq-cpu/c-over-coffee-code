#include <stdio.h>
#include <string.h>

#define ITEM_COUNT 4

static void fill_names(const char *names[], const int count)
{
    const char *const menu[] = {"Latte", "Mocha", "Chai", "Tea"};

    for (int i = 0; i < count - 1; i++) {
        names[i] = menu[i];
    }
}

static size_t longest_name(const char *const names[], const int count)
{
    size_t longest = 0;

    for (int i = 0; i < count; i++) {
        const size_t length = strlen(names[i]);

        if (length > longest) {
            longest = length;
        }
    }
    return longest;
}

int main(void)
{
    const char *names[ITEM_COUNT] = {NULL};

    fill_names(names, ITEM_COUNT);
    printf("longest name has %zu letters\n", longest_name(names, ITEM_COUNT));
    return 0;
}
