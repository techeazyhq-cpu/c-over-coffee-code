#include <stdio.h>

#define BASE 10

int main(void)
{
    const int number = 47;
    const int tens = number / BASE;
    const int ones = number % BASE;

    printf("%d\n", ones * BASE + tens);
    return 0;
}
