#include <malloc.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define BLOCK_COUNT 5

int main(void)
{
    void *blocks[BLOCK_COUNT];
    const size_t sizes[BLOCK_COUNT] = {1, 5, 17, 24, 100};

    for (size_t i = 0; i < BLOCK_COUNT; i++) {
        blocks[i] = malloc(sizes[i]);
        if (blocks[i] == NULL) {
            return 1;
        }
        printf("asked %3zu  got %p  address mod 16 = %zu  usable %zu\n",
               sizes[i], blocks[i], (size_t)((uintptr_t)blocks[i] % 16),
               malloc_usable_size(blocks[i]));
    }
    for (size_t i = 0; i < BLOCK_COUNT; i++) {
        free(blocks[i]);
    }
    return 0;
}
