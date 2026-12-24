#include <stdio.h>

int main(void)
{
    int a = 4;
    int b = a;

    a = a + 1;
    b = b + 2;
    printf("a = %d, b = %d\n", a, b);
    return 0;
}
