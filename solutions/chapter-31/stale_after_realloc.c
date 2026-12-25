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
    items[2] = 30;

    int *const favourite = &items[2];
    int *const bigger = realloc(items, BIGGER_COUNT * sizeof *bigger);

    if (bigger == NULL) {
        free(items);
        return 1;
    }
    items = bigger;
    printf("favourite: %d\n", *favourite); /* stale */
    free(items);
    return 0;
}
