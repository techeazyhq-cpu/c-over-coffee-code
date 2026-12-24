#include <stdio.h>

int main(void)
{
    int latte_price = 5;
    int mocha_price = 6;
    int *const price_slip = &latte_price;

    *price_slip = 7;
    printf("Latte now costs %d\n", latte_price);

    price_slip = &mocha_price;
    return 0;
}
