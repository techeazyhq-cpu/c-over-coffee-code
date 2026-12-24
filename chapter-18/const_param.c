#include <stdio.h>

int add_tip(const int price)
{
    price = price + 1;
    return price;
}

int main(void)
{
    printf("Total: %d\n", add_tip(5));
    return 0;
}
