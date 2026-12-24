#include <stdio.h>

#include "tax.h"

int main(void)
{
    printf("100 with tax is %.2f\n", add_tax(100.0));
    return 0;
}
