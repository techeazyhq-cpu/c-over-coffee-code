#include <stdio.h>

int main(void)
{
    int latte_price = 5;
    int *price_slip = &latte_price;

    printf("latte_price lives at   %p and holds %d\n",
           (void *)&latte_price, latte_price);
    printf("price_slip lives at    %p and holds %p\n",
           (void *)&price_slip, (void *)price_slip);
    return 0;
}
