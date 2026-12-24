#include <stdio.h>

#include "rate.h"

int main(void)
{
    const int amount = 200;

    printf("The rate is %d percent.\n", TAX_PERCENT);
    printf("The tax on %d is %d.\n", amount, tax_on(amount));
    return 0;
}
