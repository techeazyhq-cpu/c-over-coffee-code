#define _DEFAULT_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define START_CAPACITY 2
#define GROWTH_FACTOR 2


/* Makes sure there is room for at least wanted numbers, with one realloc.
   Returns 1 on success (or if there was room already), 0 on failure. */
static int reserve_ints(int **const items, size_t *const capacity,
                        const size_t wanted)
{
    if (wanted <= *capacity) {
        return 1;
    }
    int *const bigger = reallocarray(*items, wanted, sizeof **items);

    if (bigger == NULL) {
        return 0;
    }
    *items = bigger;
    *capacity = wanted;
    return 1;
}

/* Doubles the capacity when full (using reserve_ints). */
static int grow_if_full(int **const items, const size_t length,
                        size_t *const capacity)
{
    if (length < *capacity) {
        return 1;
    }
    if (*capacity > SIZE_MAX / GROWTH_FACTOR) {
        return 0;
    }
    return reserve_ints(items, capacity, *capacity * GROWTH_FACTOR);
}

static int push_int(int **const items, size_t *const length,
                    size_t *const capacity, const int value)
{
    if (!grow_if_full(items, *length, capacity)) {
        return 0;
    }
    (*items)[*length] = value;
    (*length)++;
    return 1;
}

/* Removes the last number. Does not shrink: see the answer text. */
static int pop_int(const int items[], size_t *const length, int *const value)
{
    if (*length == 0) {
        return 0;
    }
    (*length)--;
    *value = items[*length];
    return 1;
}

static int insert_int(int **const items, size_t *const length,
                      size_t *const capacity, const size_t index,
                      const int value)
{
    if (index > *length || !grow_if_full(items, *length, capacity)) {
        return 0;
    }
    memmove(*items + index + 1, *items + index,
            (*length - index) * sizeof **items);
    (*items)[index] = value;
    (*length)++;
    return 1;
}

static int remove_int(int items[], size_t *const length, const size_t index)
{
    if (index >= *length) {
        return 0;
    }
    memmove(items + index, items + index + 1,
            (*length - index - 1) * sizeof *items);
    (*length)--;
    return 1;
}

/* Trims the capacity to the length (at least one slot). */
static int shrink_to_fit(int **const items, size_t *const capacity,
                         const size_t length)
{
    const size_t wanted = length > 0 ? length : 1;
    int *const smaller = realloc(*items, wanted * sizeof **items);

    if (smaller == NULL) {
        return 0; /* the old, larger block is still valid */
    }
    *items = smaller;
    *capacity = wanted;
    return 1;
}

static void show(const char label[], const int items[], const size_t length,
                 const size_t capacity)
{
    printf("%-14s length %zu, capacity %zu:", label, length, capacity);
    for (size_t index = 0; index < length; index++) {
        printf(" %d", items[index]);
    }
    printf("\n");
}

int main(void)
{
    size_t length = 0;
    size_t capacity = START_CAPACITY;
    int *items = malloc(capacity * sizeof *items);

    if (items == NULL) {
        return 1;
    }
    for (int value = 10; value <= 50; value += 10) {
        if (!push_int(&items, &length, &capacity, value)) {
            free(items);
            return 1;
        }
    }
    show("after pushes", items, length, capacity);

    int popped = 0;

    if (pop_int(items, &length, &popped)) {
        printf("popped %d\n", popped);
    }
    show("after pop", items, length, capacity);

    if (!insert_int(&items, &length, &capacity, 1, 15)) {
        free(items);
        return 1;
    }
    show("insert 15 at 1", items, length, capacity);

    remove_int(items, &length, 0);
    show("remove index 0", items, length, capacity);

    if (!reserve_ints(&items, &capacity, 100)) {
        free(items);
        return 1;
    }
    show("reserve 100", items, length, capacity);

    if (!shrink_to_fit(&items, &capacity, length)) {
        free(items);
        return 1;
    }
    show("shrink to fit", items, length, capacity);

    free(items);
    return 0;
}
