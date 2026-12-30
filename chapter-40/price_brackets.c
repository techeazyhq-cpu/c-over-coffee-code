#include <stdio.h>

#define PRICE_PLAIN 2 + 3
#define PRICE_BRACKETED (2 + 3)

int main(void)
{
    printf("plain:     %d\n", PRICE_PLAIN * 10);
    printf("bracketed: %d\n", PRICE_BRACKETED * 10);
    return 0;
}
