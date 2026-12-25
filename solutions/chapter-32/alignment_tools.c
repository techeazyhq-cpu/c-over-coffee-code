#include <stdalign.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define LOT_BYTES 256
#define LOT_ALIGNMENT 64

static int is_aligned(const void *const pointer, const size_t alignment)
{
    return (uintptr_t)pointer % alignment == 0;
}

int main(void)
{
    unsigned char *const block = malloc(32);

    if (block == NULL) {
        return 1;
    }
    printf("malloc block        %p  16-aligned: %d\n", (void *)block,
           is_aligned(block, 16));
    printf("block + 1           %p  16-aligned: %d, 1-aligned: %d\n",
           (void *)(block + 1), is_aligned(block + 1, 16),
           is_aligned(block + 1, 1));
    printf("block + 8           %p  8-aligned: %d, 16-aligned: %d\n",
           (void *)(block + 8), is_aligned(block + 8, 8),
           is_aligned(block + 8, 16));
    free(block);

    void *const lot = aligned_alloc(LOT_ALIGNMENT, LOT_BYTES);

    if (lot == NULL) {
        return 1;
    }
    printf("aligned_alloc(64, 256) %p  64-aligned: %d\n", lot,
           is_aligned(lot, LOT_ALIGNMENT));
    free(lot);
    return 0;
}
