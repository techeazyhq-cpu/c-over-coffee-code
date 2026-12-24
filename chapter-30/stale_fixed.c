#include <stdio.h>
#include <stdlib.h>

#define FIRST_COUNT 4
#define BIGGER_COUNT 400
#define FAVOURITE_INDEX 2

int main(void)
{
    int *items = malloc(FIRST_COUNT * sizeof *items);

    if (items == NULL) {
        return 1;
    }
    for (int index = 0; index < FIRST_COUNT; index++) {
        items[index] = (index + 1) * 10;
    }

    printf("before: favourite is %d\n", items[FAVOURITE_INDEX]);

    int *const bigger = realloc(items, BIGGER_COUNT * sizeof *bigger);

    if (bigger == NULL) {
        free(items);
        return 1;
    }
    items = bigger;

    printf("after:  favourite is %d\n", items[FAVOURITE_INDEX]);

    free(items);
    return 0;
}
