#include <stdio.h>

int main(void)
{
    const int cups = 3;
    const double price_per_cup = 4.5;
    const int below_zero = -1;
    const unsigned int zero = 0;

    printf("cups * price_per_cup = %.1f\n", cups * price_per_cup);
    if (below_zero < zero) {
        printf("-1 is less than 0\n");
    } else {
        printf("-1 is NOT less than 0\n");
    }
    return 0;
}
