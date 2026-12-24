#include <stdio.h>
#include <stdlib.h>

#define PRICE_COUNT 5

int compare_prices(const void *const left, const void *const right)
{
    const int *const left_price = left;
    const int *const right_price = right;

    if (*left_price < *right_price) {
        return -1;
    }
    if (*left_price > *right_price) {
        return 1;
    }
    return 0;
}

int main(void)
{
    int prices[PRICE_COUNT] = {6, 3, 5, 2, 4};

    qsort(prices, PRICE_COUNT, sizeof prices[0], compare_prices);

    for (int i = 0; i < PRICE_COUNT; i++) {
        printf("%d ", prices[i]);
    }
    printf("\n");
    return 0;
}
