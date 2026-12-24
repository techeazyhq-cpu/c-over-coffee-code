#include <stdio.h>

int main(void)
{
    int a, b = 5;       /* only b gets a value */

    printf("b = %d\n", b);
    printf("a = %d\n", a);
    return 0;
}
