#include <stdio.h>
#include <stdlib.h>

#define MIB (1024 * 1024)

int main(void)
{
    char *block = malloc(1 * MIB);

    if (block == NULL) {
        return 1;
    }
    printf("1 MiB   at %p\n", (void *)block);

    for (int size_mib = 2; size_mib <= 64; size_mib *= 4) {
        char *const bigger = realloc(block, (size_t)size_mib * MIB);

        if (bigger == NULL) {
            free(block);
            return 1;
        }
        printf("%2d MiB  at %p  %s\n", size_mib, (void *)bigger,
               bigger == block ? "same place" : "MOVED");
        block = bigger;
    }

    free(block);
    return 0;
}
