#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define ITEM_COUNT ((size_t)SIZE_MAX / sizeof(int) + 2)

int main(void)
{
    /* One request that is far too big. */
    void *const huge = malloc(SIZE_MAX);

    printf("malloc(SIZE_MAX)  gave %p\n", huge);

    /* count * size wraps around to a small number. */
    const size_t wrapped = ITEM_COUNT * sizeof(int);

    printf("count * size wraps to %zu bytes\n", wrapped);

    int *const by_malloc = malloc(wrapped);
    int *const by_calloc = calloc(ITEM_COUNT, sizeof(int));

    printf("malloc(count * size) gave %s\n",
           by_malloc != NULL ? "a block (too small!)" : "NULL");
    printf("calloc(count, size)  gave %s\n",
           by_calloc != NULL ? "a block" : "NULL");

    free(by_malloc);
    free(by_calloc);
    free(huge);
    return 0;
}
