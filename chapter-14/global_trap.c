#include <stdio.h>

int discount_percent = 0;             /* anyone can change this */

int price_after_discount(const int price)
{
    return price - price * discount_percent / 100;
}

void start_happy_hour(void)
{
    discount_percent = 20;            /* nobody ever sets it back */
}

int main(void)
{
    printf("Before: %d\n", price_after_discount(200));
    start_happy_hour();
    printf("After:  %d\n", price_after_discount(200));
    return 0;
}
