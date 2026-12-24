#include <stdio.h>
#include <stdlib.h>

#define ITEM_COUNT 1000000
#define ROUND_COUNT 500

static long sum_items(const int items[], const size_t count)
{
    long total = 0;

    for (size_t index = 0; index < count; index++) {
        total += items[index];
    }
    return total;
}

int main(void)
{
    int *const items = malloc(ITEM_COUNT * sizeof *items);
    long grand_total = 0;

    if (items == NULL) {
        return 1;
    }
    for (int index = 0; index < ITEM_COUNT; index++) {
        items[index] = index % 100;
    }
    for (int round = 0; round < ROUND_COUNT; round++) {
        grand_total += sum_items(items, ITEM_COUNT);
    }
    printf("total = %ld\n", grand_total);
    free(items);
    return 0;
}
