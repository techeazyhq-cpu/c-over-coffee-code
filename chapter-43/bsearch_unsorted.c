#include <stdio.h>
#include <stdlib.h>

#define PRICE_COUNT 7

static int compare_ints(const void *const first, const void *const second)
{
    const int left = *(const int *)first;
    const int right = *(const int *)second;

    return (left > right) - (left < right);
}

int main(void)
{
    int prices[PRICE_COUNT] = { 450, 275, 600, 275, 350, 125, 500 };
    const int wanted = 125;

    int *found = bsearch(&wanted, prices, PRICE_COUNT, sizeof prices[0],
                         compare_ints);
    printf("unsorted: %s\n", found != NULL ? "found" : "NOT FOUND");

    qsort(prices, PRICE_COUNT, sizeof prices[0], compare_ints);
    found = bsearch(&wanted, prices, PRICE_COUNT, sizeof prices[0],
                    compare_ints);
    printf("sorted:   %s\n", found != NULL ? "found" : "NOT FOUND");
    return EXIT_SUCCESS;
}
