#include <stdio.h>
#include <stdlib.h>

#define BLOCK_BYTES (1024UL * 1024UL * 1024UL)

int main(void)
{
    char *const block = malloc(BLOCK_BYTES);
    if (block == NULL) {
        printf("malloc of 1 GiB failed\n");
        return EXIT_FAILURE;
    }

    printf("malloc of 1 GiB worked\n");
    free(block);
    return EXIT_SUCCESS;
}
