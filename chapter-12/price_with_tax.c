#include <stdio.h>

#define TAX_PERCENT 5.0

double price_with_tax(const double price)
{
    return price + price * TAX_PERCENT / 100.0;
}

int main(void)
{
    const double latte_price = 4.00;
    const double mocha_price = 5.50;

    printf("Latte with tax: %.2f\n", price_with_tax(latte_price));
    printf("Mocha with tax: %.2f\n", price_with_tax(mocha_price));
    return 0;
}
