#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ITEM_COUNT 30000

static void bubble_sort(int values[], const size_t count)
{
    for (size_t pass = 0; pass + 1 < count; pass++) {
        for (size_t i = 0; i + 1 < count - pass; i++) {
            if (values[i] > values[i + 1]) {
                const int held = values[i];

                values[i] = values[i + 1];
                values[i + 1] = held;
            }
        }
    }
}

static int compare_ints(const void *const first, const void *const second)
{
    const int left = *(const int *)first;
    const int right = *(const int *)second;

    return (left > right) - (left < right);
}

static double seconds_since(const clock_t start)
{
    return (double)(clock() - start) / CLOCKS_PER_SEC;
}

int main(void)
{
    static int by_hand[ITEM_COUNT];
    static int by_library[ITEM_COUNT];

    srand(7);
    for (size_t i = 0; i < ITEM_COUNT; i++) {
        by_hand[i] = rand();
        by_library[i] = by_hand[i];
    }

    clock_t start = clock();
    bubble_sort(by_hand, ITEM_COUNT);
    printf("bubble sort: %.4f seconds\n", seconds_since(start));

    start = clock();
    qsort(by_library, ITEM_COUNT, sizeof by_library[0], compare_ints);
    printf("qsort:       %.4f seconds\n", seconds_since(start));

    for (size_t i = 0; i < ITEM_COUNT; i++) {
        if (by_hand[i] != by_library[i]) {
            printf("different at %zu\n", i);
            return EXIT_FAILURE;
        }
    }
    puts("both lists are the same");
    return EXIT_SUCCESS;
}
