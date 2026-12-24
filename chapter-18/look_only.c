#include <stdio.h>

int main(void)
{
    int latte_price = 5;
    int mocha_price = 6;
    const int *price_slip = &latte_price;

    printf("Looking at %d\n", *price_slip);

    price_slip = &mocha_price;
    printf("Now looking at %d\n", *price_slip);

    *price_slip = 9;
    return 0;
}
