#include <stdio.h>

int mystery(const int number)
{
    if (number == 0) {
        return 0;
    }
    return number % 10 + mystery(number / 10);
}

int main(void)
{
    printf("mystery(7)    = %d\n", mystery(7));
    printf("mystery(123)  = %d\n", mystery(123));
    printf("mystery(9050) = %d\n", mystery(9050));
    return 0;
}
