#include <stdio.h>

int main(void)
{
    double price = 0.0;

    printf("Price: ");
    scanf("%lf", &price);
    printf("Twice the price: %.2f\n", price * 2);
    return 0;
}
