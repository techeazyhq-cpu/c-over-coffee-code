#include <stdio.h>

int main(void)
{
    double price = 2.50;
    int *slip = &price;

    printf("%d\n", *slip);
    return 0;
}
