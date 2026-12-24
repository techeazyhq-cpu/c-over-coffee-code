#include <stdio.h>
#include <stdlib.h>

#define FIRST_COUNT 5
#define SMALLER_COUNT 2

int main(void)
{
    /* Rule 1: a null pointer means "nothing to move yet", like malloc. */
    int *items = realloc(NULL, FIRST_COUNT * sizeof *items);

    if (items == NULL) {
        return 1;
    }
    for (int index = 0; index < FIRST_COUNT; index++) {
        items[index] = (index + 1) * 10;
    }

    /* Rule 2: asking for less keeps the first part. */
    int *const smaller = realloc(items, SMALLER_COUNT * sizeof *smaller);

    if (smaller == NULL) {
        free(items);
        return 1;
    }
    items = smaller;
    printf("kept %d and %d\n", items[0], items[1]);

    free(items);
    return 0;
}
