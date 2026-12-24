#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define START_CAPACITY 2
#define GROWTH_FACTOR 2

/* Adds value at the end. Doubles the capacity when the array is full.
   Returns 1 on success and 0 on failure; on failure nothing is lost. */
static int push_int(int **const items, size_t *const length,
                    size_t *const capacity, const int value)
{
    if (*length == *capacity) {
        if (*capacity > SIZE_MAX / GROWTH_FACTOR / sizeof **items) {
            return 0;
        }

        const size_t new_capacity = *capacity * GROWTH_FACTOR;
        int *const bigger = realloc(*items, new_capacity * sizeof **items);

        if (bigger == NULL) {
            return 0;
        }
        printf("  (room for %zu numbers, now room for %zu)\n", *capacity,
               new_capacity);
        *items = bigger;
        *capacity = new_capacity;
    }

    (*items)[*length] = value;
    (*length)++;
    return 1;
}

int main(void)
{
    size_t length = 0;
    size_t capacity = START_CAPACITY;
    int *items = malloc(capacity * sizeof *items);
    int value = 0;

    if (items == NULL) {
        return 1;
    }

    while (scanf("%d", &value) == 1) {
        if (!push_int(&items, &length, &capacity, value)) {
            fprintf(stderr, "Out of memory.\n");
            free(items);
            return 1;
        }
    }

    printf("length %zu, capacity %zu\n", length, capacity);
    for (size_t index = 0; index < length; index++) {
        printf("%d ", items[index]);
    }
    printf("\n");

    free(items);
    return 0;
}
