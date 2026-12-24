#include <stdio.h>

void swap_slips(const int **const first_holder,
                const int **const second_holder)
{
    const int *const spare_slip = *first_holder;

    *first_holder = *second_holder;
    *second_holder = spare_slip;
}

int main(void)
{
    const int latte_price = 5;
    const int mocha_price = 6;
    const int *left_slip = &latte_price;
    const int *right_slip = &mocha_price;

    printf("Before: left sees %d, right sees %d\n", *left_slip, *right_slip);
    swap_slips(&left_slip, &right_slip);
    printf("After:  left sees %d, right sees %d\n", *left_slip, *right_slip);
    printf("Prices untouched: latte %d, mocha %d\n", latte_price, mocha_price);
    return 0;
}
