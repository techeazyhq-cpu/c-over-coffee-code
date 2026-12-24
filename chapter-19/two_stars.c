#include <stdio.h>

int main(void)
{
    int latte_price = 5;
    int *price_slip = &latte_price;
    int **slip_holder = &price_slip;

    printf("slip_holder holds   %p  (where price_slip lives)\n",
           (void *)slip_holder);
    printf("*slip_holder holds  %p  (where latte_price lives)\n",
           (void *)*slip_holder);
    printf("**slip_holder is    %d  (the price itself)\n", **slip_holder);

    **slip_holder = 6;
    printf("latte_price is now  %d\n", latte_price);
    return 0;
}
