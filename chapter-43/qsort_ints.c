#include <stdio.h>
#include <stdlib.h>

#define PRICE_COUNT 7

static int compare_ints(const void *const first, const void *const second)
{
    const int left = *(const int *)first;
    const int right = *(const int *)second;

    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static void print_ints(const char label[], const int values[],
                       const size_t count)
{
    printf("%s", label);
    for (size_t i = 0; i < count; i++) {
        printf(" %d", values[i]);
    }
    putchar('\n');
}

int main(void)
{
    int prices[PRICE_COUNT] = { 450, 275, 600, 275, 350, 125, 500 };

    print_ints("before:", prices, PRICE_COUNT);
    qsort(prices, PRICE_COUNT, sizeof prices[0], compare_ints);
    print_ints("after: ", prices, PRICE_COUNT);
    return EXIT_SUCCESS;
}
