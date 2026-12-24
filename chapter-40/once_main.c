#include <stdio.h>

#include "pragma_once.h"
#include "pragma_once.h"

int main(void)
{
    const money_t price = { 250 };
    printf("%d\n", price.cents);
    return 0;
}
