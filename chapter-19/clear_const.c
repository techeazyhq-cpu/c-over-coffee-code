#include <stdio.h>

void clear_slip(int *const slip)
{
    slip = NULL;
}

int main(void)
{
    int latte_price = 5;
    int *price_slip = &latte_price;

    clear_slip(price_slip);
    printf("The slip points at %d.\n", *price_slip);
    return 0;
}
