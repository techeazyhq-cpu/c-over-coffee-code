#include <stdio.h>
#include <stdlib.h>

#define BLOCK_COUNT 3
#define BLOCK_BYTES 100
#define DEPTH 3

static void walk_down(const int level)
{
    int marker = level;
    printf("  level %d: marker is at %p\n", level, (const void *)&marker);
    if (level < DEPTH) {
        walk_down(level + 1);
    }
}

int main(void)
{
    char *blocks[BLOCK_COUNT];

    printf("Three malloc calls, one after another:\n");
    for (int i = 0; i < BLOCK_COUNT; i++) {
        blocks[i] = malloc(BLOCK_BYTES);
        printf("  block %d is at %p\n", i, (const void *)blocks[i]);
    }

    printf("Three nested function calls:\n");
    walk_down(1);

    for (int i = 0; i < BLOCK_COUNT; i++) {
        free(blocks[i]);
    }
    return 0;
}
