#include <stdio.h>
#include <stdlib.h>

#define ITEM_COUNT 4

int main(void)
{
    int *const items = malloc(ITEM_COUNT * sizeof *items);

    if (items == NULL) {
        return 1;
    }
    for (int index = 0; index < ITEM_COUNT; index++) {
        items[index] = index;
    }
    free(items + 1); /* the bug: not the address malloc gave us */
    printf("done\n");
    return 0;
}
