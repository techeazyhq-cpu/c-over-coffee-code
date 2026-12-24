#include <stdio.h>

int main(void)
{
    int a = 10;
    int b = 20;
    int *slip = &a;

    *slip = *slip + 5;
    slip = &b;
    *slip = *slip + 5;

    printf("%d %d\n", a, b);
    return 0;
}
