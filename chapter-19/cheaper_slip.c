#include <stdio.h>

void pick_cheaper(const int **const chosen_holder,
                  const int *const first_slip,
                  const int *const second_slip)
{
    if (*first_slip <= *second_slip) {
        *chosen_holder = first_slip;
    } else {
        *chosen_holder = second_slip;
    }
}

int main(void)
{
    const int latte_price = 5;
    const int mocha_price = 6;
    const int *cheaper_slip = NULL;

    pick_cheaper(&cheaper_slip, &latte_price, &mocha_price);
    printf("The cheaper drink costs %d\n", *cheaper_slip);

    if (cheaper_slip == &latte_price) {
        printf("The slip points at the latte house.\n");
    }
    return 0;
}
