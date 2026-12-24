#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>

#define PRICE_COUNT 6

enum direction {
    DIRECTION_UP = 1,
    DIRECTION_DOWN = -1
};

static int compare_with_direction(const void *const first,
                                  const void *const second,
                                  void *const context)
{
    const enum direction *const direction = context;
    const int left = *(const int *)first;
    const int right = *(const int *)second;

    return *direction * ((left > right) - (left < right));
}

static void show(const char label[], const int prices[], const size_t count)
{
    printf("%-6s", label);
    for (size_t i = 0; i < count; i++) {
        printf(" %d", prices[i]);
    }
    putchar('\n');
}

int main(void)
{
    int prices[PRICE_COUNT] = { 450, 275, 600, 125, 300, 525 };
    enum direction direction = DIRECTION_UP;

    qsort_r(prices, PRICE_COUNT, sizeof prices[0], compare_with_direction,
            &direction);
    show("up:", prices, PRICE_COUNT);

    direction = DIRECTION_DOWN;
    qsort_r(prices, PRICE_COUNT, sizeof prices[0], compare_with_direction,
            &direction);
    show("down:", prices, PRICE_COUNT);
    return EXIT_SUCCESS;
}
