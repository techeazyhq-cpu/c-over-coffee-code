#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define BLOCK_COUNT 10
#define BLOCK_BYTES 32
#define LEVELS 10

/* heap_walker */
static void heap_walker(void)
{
    char *blocks[BLOCK_COUNT];

    for (int i = 0; i < BLOCK_COUNT; i++) {
        blocks[i] = malloc(BLOCK_BYTES);
        if (blocks[i] == NULL) {
            return;
        }
        if (i > 0) {
            printf("block %d is %td bytes after block %d\n", i,
                   blocks[i] - blocks[i - 1], i - 1);
        }
    }
    for (int i = 0; i < BLOCK_COUNT; i++) {
        free(blocks[i]);
    }
}

/* stack_walker */
static void stack_walker(const int level, const char *const previous)
{
    char marker = 0;

    if (previous != NULL) {
        printf("level %d: %p, %td bytes from the level above\n", level,
               (const void *)&marker, previous - &marker);
    } else {
        printf("level %d: %p\n", level, (const void *)&marker);
    }
    if (level < LEVELS) {
        stack_walker(level + 1, &marker);
    }
}

int main(void)
{
    heap_walker();
    stack_walker(1, NULL);
    return 0;
}
