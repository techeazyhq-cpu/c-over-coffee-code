#include <stdio.h>

/* No prototype for half_price: the compiler has to guess. */

int main(void)
{
    printf("half of 7.50 is %.2f\n", half_price(7.50));
    return 0;
}
