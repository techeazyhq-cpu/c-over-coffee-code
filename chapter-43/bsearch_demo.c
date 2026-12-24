#include <stdio.h>
#include <stdlib.h>

#define ITEM_COUNT 1000000

static size_t comparison_count;

static int compare_ints(const void *const first, const void *const second)
{
    const int left = *(const int *)first;
    const int right = *(const int *)second;

    comparison_count++;
    return (left > right) - (left < right);
}

static void find_and_report(const int sorted[], const size_t count,
                            const int wanted)
{
    comparison_count = 0;
    const int *const found =
        bsearch(&wanted, sorted, count, sizeof sorted[0], compare_ints);

    if (found == NULL) {
        printf("%7d: not found (%zu comparisons)\n", wanted,
               comparison_count);
    } else {
        printf("%7d: found at index %td (%zu comparisons)\n", wanted,
               found - sorted, comparison_count);
    }
}

int main(void)
{
    int *const evens = malloc(ITEM_COUNT * sizeof *evens);

    if (evens == NULL) {
        return EXIT_FAILURE;
    }
    for (size_t i = 0; i < ITEM_COUNT; i++) {
        evens[i] = (int)(2 * i);
    }

    find_and_report(evens, ITEM_COUNT, 0);
    find_and_report(evens, ITEM_COUNT, 1000000);
    find_and_report(evens, ITEM_COUNT, 1999998);
    find_and_report(evens, ITEM_COUNT, 777);
    free(evens);
    return EXIT_SUCCESS;
}
