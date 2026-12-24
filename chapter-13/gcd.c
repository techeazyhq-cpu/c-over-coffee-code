#include <stdio.h>

int gcd(const int first, const int second)
{
    if (second == 0) {
        return first;
    }
    return gcd(second, first % second);
}

int main(void)
{
    printf("gcd(48, 18)  = %d\n", gcd(48, 18));
    printf("gcd(100, 75) = %d\n", gcd(100, 75));
    printf("gcd(17, 5)   = %d\n", gcd(17, 5));
    printf("gcd(7, 0)    = %d\n", gcd(7, 0));
    return 0;
}
