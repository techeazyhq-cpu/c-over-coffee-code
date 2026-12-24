#include <stdio.h>

double price_with_tax(const double price, const double tax_percent);

int main(void)
{
    printf("Latte with tax: %.2f\n", price_with_tax(4.00));
    printf("Latte with tax: %.2f\n", price_with_tax(4.00, 5.0, 1.0));
    return 0;
}

double price_with_tax(const double price, const double tax_percent)
{
    return price + price * tax_percent / 100.0;
}
