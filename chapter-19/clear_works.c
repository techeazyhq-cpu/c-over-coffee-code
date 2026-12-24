#include <stdio.h>

void clear_slip(int **const slip_holder)
{
    *slip_holder = NULL;
}

int main(void)
{
    int latte_price = 5;
    int *price_slip = &latte_price;

    clear_slip(&price_slip);

    if (price_slip == NULL) {
        printf("The slip is blank.\n");
    } else {
        printf("The slip still points at %d.\n", *price_slip);
    }
    return 0;
}
