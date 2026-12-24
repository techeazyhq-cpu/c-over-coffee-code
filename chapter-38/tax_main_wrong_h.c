#include <stdio.h>

#include "tax.h"

int add_tax(const int amount);

int main(void)
{
    printf("100 with tax is %d\n", add_tax(100));
    return 0;
}
