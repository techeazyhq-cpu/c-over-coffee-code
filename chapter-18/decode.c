#include <stdio.h>

int main(void)
{
    int number = 10;
    int other = 20;

    const int *a = &number;
    int const *b = &number;
    int *const c = &number;
    const int *const d = &number;
    const char *const e = "Latte";

    a = &other;
    b = &other;
    *c = 11;

    printf("%d %d %d %d %s\n", *a, *b, *c, *d, e);
    return 0;
}
