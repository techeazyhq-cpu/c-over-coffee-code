#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define START_COUNT 3
#define HUGE_COUNT (SIZE_MAX / sizeof(int) / 2)

/* Grows *items to new_count ints. On failure, *items is left untouched. */
static int grow_items(int **const items, const size_t new_count)
{
    int *const bigger = realloc(*items, new_count * sizeof **items);

    if (bigger == NULL) {
        return 0;
    }
    *items = bigger;
    return 1;
}

int main(void)
{
    int *items = malloc(START_COUNT * sizeof *items);

    if (items == NULL) {
        return 1;
    }
    for (int index = 0; index < START_COUNT; index++) {
        items[index] = (index + 1) * 10;
    }

    if (!grow_items(&items, HUGE_COUNT)) {
        printf("Could not grow. The old data is still here: %d %d %d\n",
               items[0], items[1], items[2]);
    }

    free(items);
    return 0;
}
