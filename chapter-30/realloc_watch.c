#include <stdio.h>
#include <stdlib.h>

#define START_COUNT 4
#define STEP_COUNT 4
#define ROUND_COUNT 6
#define NEIGHBOUR_BYTES 24

/* Grows one array round by round and reports whether it moved.
   With a neighbour, a new small unit is rented right after each growth. */
static int watch_growth(const int with_neighbour)
{
    void *neighbours[ROUND_COUNT] = {NULL};
    size_t count = START_COUNT;
    int *items = malloc(count * sizeof *items);

    if (items == NULL) {
        return 0;
    }
    printf("start    %2zu ints at %p\n", count, (void *)items);

    for (int round = 0; round < ROUND_COUNT; round++) {
        if (with_neighbour) {
            neighbours[round] = malloc(NEIGHBOUR_BYTES);
        }
        count += STEP_COUNT;
        int *const bigger = realloc(items, count * sizeof *bigger);

        if (bigger == NULL) {
            free(items);
            return 0;
        }
        printf("round %d  %2zu ints at %p  %s\n", round + 1, count,
               (void *)bigger, bigger == items ? "same place" : "MOVED");
        items = bigger;
    }

    for (int round = 0; round < ROUND_COUNT; round++) {
        free(neighbours[round]);
    }
    free(items);
    return 1;
}

int main(void)
{
    printf("--- alone at the end of the heap ---\n");
    if (!watch_growth(0)) {
        return 1;
    }
    printf("--- a neighbour moves in after every growth ---\n");
    if (!watch_growth(1)) {
        return 1;
    }
    return 0;
}
