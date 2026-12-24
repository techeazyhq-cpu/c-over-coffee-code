#include <stdio.h>
#include <stdlib.h>

#define FIRST_COUNT 4
#define BIGGER_COUNT 400

int main(void)
{
    int *items = malloc(FIRST_COUNT * sizeof *items);

    if (items == NULL) {
        return 1;
    }
    for (int index = 0; index < FIRST_COUNT; index++) {
        items[index] = (index + 1) * 10;
    }

    int *const favourite = &items[2];
    printf("before: favourite points to %d\n", *favourite);

    int *const bigger = realloc(items, BIGGER_COUNT * sizeof *bigger);

    if (bigger == NULL) {
        free(items);
        return 1;
    }
    items = bigger;

    printf("after:  favourite points to %d\n", *favourite);

    free(items);
    return 0;
}
