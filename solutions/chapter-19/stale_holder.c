#include <stdio.h>

/* The bug: the address of a local slip is returned. The slip dies with the tray. */
static int **make_holder(void)
{
    int price = 5;
    int *price_slip = &price;

    return &price_slip;
}

int main(void)
{
    int **holder = make_holder();

    printf("price: %d\n", **holder);   /* follows a stale slip */
    return 0;
}
