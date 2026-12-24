#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define START_COUNT 3
#define HUGE_COUNT (SIZE_MAX / sizeof(int) / 2)

int main(void)
{
    int *items = malloc(START_COUNT * sizeof *items);

    if (items == NULL) {
        return 1;
    }

    items = realloc(items, HUGE_COUNT * sizeof *items);
    if (items == NULL) {
        printf("Could not grow. The old data is lost.\n");
        return 1;
    }

    free(items);
    return 0;
}
