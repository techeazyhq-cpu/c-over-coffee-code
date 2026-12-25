#include <stdio.h>
#include <stdlib.h>

/* Numbers first..last in a new block, or NULL if last < first. */
static int *create_range(const int first, const int last)
{
    if (last < first) {
        return NULL;
    }

    const size_t count = (size_t)((long)last - first) + 1;
    int *const range = malloc(count * sizeof *range);

    if (range == NULL) {
        return NULL;
    }
    for (size_t index = 0; index < count; index++) {
        range[index] = first + (int)index;
    }
    return range;
}

static void destroy_range(int **const range_holder)
{
    free(*range_holder);
    *range_holder = NULL;
}

int main(void)
{
    int *range = create_range(3, 7);

    if (range == NULL) {
        return 1;
    }
    for (int index = 0; index < 5; index++) {
        printf("%d ", range[index]);
    }
    printf("\n");
    destroy_range(&range);

    range = create_range(7, 3);
    printf("create_range(7, 3) gives %s\n", range == NULL ? "NULL" : "a block");
    destroy_range(&range);
    return 0;
}
