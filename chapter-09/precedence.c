#include <stdio.h>

int main(void)
{
    int first = 0;
    int second = 0;

    printf("2 + 3 * 4     = %d\n", 2 + 3 * 4);
    printf("(2 + 3) * 4   = %d\n", (2 + 3) * 4);
    printf("10 - 4 - 3    = %d\n", 10 - 4 - 3);
    printf("100 / 10 / 5  = %d\n", 100 / 10 / 5);
    printf("100 / (10 / 5)= %d\n", 100 / (10 / 5));
    first = second = 4;
    printf("first = second = 4 gives first %d, second %d\n", first, second);
    return 0;
}
