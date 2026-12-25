#include <stdio.h>
#include <stdlib.h>

#define PASS_COUNT 1000
#define BLOCK_BYTES 50

int main(void)
{
    for (int pass = 0; pass < PASS_COUNT; pass++) {
        char *const block = malloc(BLOCK_BYTES);

        if (block == NULL) {
            return 1;
        }
        block[0] = (char)pass; /* use it, then forget to free it */
    }
    printf("done\n");
    return 0;
}
