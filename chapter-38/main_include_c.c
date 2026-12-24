#include <stdio.h>

#include "price.c"

int main(void)
{
    printf("Three cups cost %d\n", price_of_cups(3));
    return 0;
}
