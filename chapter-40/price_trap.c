#include <stdio.h>

#define PRICE_BAD 2 + 3
#define PRICE_OK (2 + 3)

int main(void)
{
    printf("bad: %d\n", PRICE_BAD * 10);
    printf("ok:  %d\n", PRICE_OK * 10);
    return 0;
}
