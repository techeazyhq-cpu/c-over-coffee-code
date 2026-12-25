#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "map_tools.h"

#define KIB 1024UL

int main(void)
{
    const unsigned long sizes_in_kib[] = {1, 64, 128, 256, 1024};
    const size_t size_count = sizeof sizes_in_kib / sizeof sizes_in_kib[0];

    for (size_t i = 0; i < size_count; i++) {
        char *const block = malloc(sizes_in_kib[i] * KIB);
        char name[NAME_SIZE];
        char permissions[PERMISSIONS_SIZE] = "";
        uintptr_t start = 0;
        uintptr_t end = 0;

        if (block == NULL) {
            return 1;
        }
        block[0] = 1;       /* touch it, so it is really mapped */
        if (find_region(block, name, sizeof name, permissions, &start, &end)) {
            printf("%5lu KiB: %s\n", sizes_in_kib[i],
                   strstr(name, "[heap]") != NULL ? "[heap]" : "its own mapping");
        }
        free(block);
    }
    return 0;
}
