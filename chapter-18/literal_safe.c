#include <stdio.h>

int main(void)
{
    const char *drink_name = "Latte";

    printf("Before: %s\n", drink_name);
    drink_name[0] = 'l';
    printf("After: %s\n", drink_name);
    return 0;
}
