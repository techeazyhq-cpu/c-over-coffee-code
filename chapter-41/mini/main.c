#include <stdio.h>

#include "drink.h"

static void show_price(const char name[])
{
    const int price = drink_price(name);

    if (price < 0) {
        printf("%-7s not sold\n", name);
    } else {
        printf("%-7s %d %s\n", name, price, PRICE_UNIT);
    }
}

int main(void)
{
    show_price("coffee");
    show_price("tea");
    show_price("juice");
    return 0;
}
