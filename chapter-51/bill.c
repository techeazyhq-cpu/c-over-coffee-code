#include <stdio.h>

#define ITEM_COUNT 4
#define TAX_PERCENT 10

static int sum_prices(const int prices[], const int count)
{
    int total = 0;

    for (int i = 1; i < count; i++) {
        total += prices[i];
    }
    return total;
}

static int add_tax(const int amount)
{
    return amount + amount * TAX_PERCENT / 100;
}

int main(void)
{
    const int prices[ITEM_COUNT] = {250, 300, 450, 120};
    const int subtotal = sum_prices(prices, ITEM_COUNT);
    const int total = add_tax(subtotal);

    printf("subtotal %d, total %d\n", subtotal, total);
    return 0;
}
