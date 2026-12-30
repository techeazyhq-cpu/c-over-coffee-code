#include <stdio.h>

#define SEAT_PRICE 5
static const int seat_price_const = 5;

int main(void)
{
    const int *const price_slip = &seat_price_const;
    printf("%d\n", *price_slip);
    const int *const macro_slip = &SEAT_PRICE;
    printf("%d\n", *macro_slip);
    return 0;
}
