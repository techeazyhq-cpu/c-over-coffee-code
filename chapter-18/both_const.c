#include <stdio.h>

int main(void)
{
    int latte_price = 5;
    int mocha_price = 6;
    const int *const price_slip = &latte_price;

    printf("Reading %d\n", *price_slip);

    *price_slip = 7;
    price_slip = &mocha_price;
    return 0;
}
