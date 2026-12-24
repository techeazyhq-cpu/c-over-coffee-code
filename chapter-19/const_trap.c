#include <stdio.h>

void point_at_cheaper(const int **const chosen_holder, const int *const house)
{
    *chosen_holder = house;
}

int main(void)
{
    const int latte_price = 5;
    int mocha_price = 6;
    int *plain_slip = &mocha_price;

    point_at_cheaper(&plain_slip, &latte_price);
    *plain_slip = 99;
    printf("latte_price is %d\n", latte_price);
    return 0;
}
