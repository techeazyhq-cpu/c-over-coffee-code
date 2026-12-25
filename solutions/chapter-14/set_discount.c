#include <stdio.h>

/* the discount is private to this function. */
static int set_discount(const int new_percent)
{
    static int discount_percent = 0;

    if (new_percent >= 0) {
        discount_percent = new_percent;    /* pass -1 to only read it */
    }
    return discount_percent;
}

static int price_after_discount(const int price)
{
    return price - price * set_discount(-1) / 100;
}

int main(void)
{
    printf("Before: %d\n", price_after_discount(200));
    set_discount(20);
    printf("After:  %d\n", price_after_discount(200));
    return 0;
}
