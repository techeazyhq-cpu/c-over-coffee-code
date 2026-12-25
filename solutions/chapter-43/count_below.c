/* Exercise 36: how many items of a sorted array are less than 'limit'?
   This is the position of the first item that is not less than 'limit'. */
#include <stdio.h>
#include <stdlib.h>

#define TEST_SIZE 40
#define TEST_ROUNDS 2000

static size_t count_below(const int sorted[], const size_t count, const int limit)
{
    size_t low = 0;
    size_t high = count;             /* the answer is in [low, high] */

    while (low < high) {
        const size_t middle = low + (high - low) / 2;

        if (sorted[middle] < limit) {
            low = middle + 1;        /* the middle item is below: look right */
        } else {
            high = middle;           /* the middle item may be the first one */
        }
    }
    return low;
}

static size_t count_below_slowly(const int sorted[], const size_t count, const int limit)
{
    size_t below = 0;

    for (size_t i = 0; i < count; i++) {
        if (sorted[i] < limit) {
            below++;
        }
    }
    return below;
}

static int compare_ints(const void *const first, const void *const second)
{
    const int left = *(const int *)first;
    const int right = *(const int *)second;

    return (left > right) - (left < right);
}

int main(void)
{
    const int prices[] = { 125, 275, 275, 275, 350, 450, 500, 600 };
    const size_t count = sizeof prices / sizeof prices[0];
    const int limits[] = { 0, 125, 126, 275, 276, 600, 601 };

    for (size_t i = 0; i < sizeof limits / sizeof limits[0]; i++) {
        printf("count_below(limit %3d) = %zu\n", limits[i],
               count_below(prices, count, limits[i]));
    }
    printf("empty array: %zu\n", count_below(prices, 0, 100));

    srand(5);
    size_t wrong = 0;

    for (int round = 0; round < TEST_ROUNDS; round++) {
        int values[TEST_SIZE];

        for (size_t i = 0; i < TEST_SIZE; i++) {
            values[i] = rand() % 30;               /* many equal values */
        }
        qsort(values, TEST_SIZE, sizeof values[0], compare_ints);
        for (int limit = -1; limit <= 31; limit++) {
            if (count_below(values, TEST_SIZE, limit)
                != count_below_slowly(values, TEST_SIZE, limit)) {
                wrong++;
            }
        }
    }
    printf("checked against a slow loop: %zu wrong answers\n", wrong);
    return wrong == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
