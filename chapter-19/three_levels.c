#include <stdio.h>

int main(void)
{
    int latte_price = 5;
    int *price_slip = &latte_price;
    int **slip_holder = &price_slip;
    int ***holder_of_holder = &slip_holder;

    printf("***holder_of_holder = %d\n", ***holder_of_holder);
    printf(" **holder_of_holder is the slip, %p\n", (void *)**holder_of_holder);
    printf("  *holder_of_holder is the holder, %p\n", (void *)*holder_of_holder);
    return 0;
}
