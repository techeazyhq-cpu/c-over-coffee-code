#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OLD_COUNT 3
#define NEW_COUNT 6

/* Moves house by hand: rent, copy, give back. Returns NULL on failure,
   and then the old block is untouched. */
static int *grow_by_hand(int *const old_items, const size_t old_count,
                         const size_t new_count)
{
    int *const new_items = malloc(new_count * sizeof *new_items);

    if (new_items == NULL) {
        return NULL;
    }
    memcpy(new_items, old_items, old_count * sizeof *new_items);
    free(old_items);
    return new_items;
}

int main(void)
{
    int *items = malloc(OLD_COUNT * sizeof *items);

    if (items == NULL) {
        return 1;
    }
    for (int index = 0; index < OLD_COUNT; index++) {
        items[index] = (index + 1) * 10;
    }

    int *const bigger = grow_by_hand(items, OLD_COUNT, NEW_COUNT);

    if (bigger == NULL) {
        free(items);
        return 1;
    }
    items = bigger;
    items[3] = 40;

    printf("%d %d %d %d\n", items[0], items[1], items[2], items[3]);

    free(items);
    return 0;
}
