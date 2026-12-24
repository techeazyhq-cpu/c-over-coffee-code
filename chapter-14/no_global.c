#include <stdio.h>

int price_after_discount(const int price, const int discount_percent)
{
    return price - price * discount_percent / 100;
}

int main(void)
{
    const int happy_hour_percent = 20;

    printf("Normal:     %d\n", price_after_discount(200, 0));
    printf("Happy hour: %d\n", price_after_discount(200, happy_hour_percent));
    return 0;
}
