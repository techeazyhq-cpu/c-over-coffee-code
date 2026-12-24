#include <stdio.h>

/* A locker for a number of cups OR a discount. Never both at once. */
union cup_or_discount {
    int cups;
    double discount_percent;
};

int main(void)
{
    union cup_or_discount box = {0};

    box.cups = 3;
    printf("cups, read as cups          = %d\n", box.cups);
    printf("cups, read as discount      = %g\n", box.discount_percent);

    box.discount_percent = 12.7;
    printf("discount, read as discount  = %g\n", box.discount_percent);
    printf("discount, read as cups      = %d\n", box.cups);
    return 0;
}
