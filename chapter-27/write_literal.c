#include <stdio.h>

int main(void)
{
    char *const motto = "coffee first";

    printf("Before: %s\n", motto);
    motto[0] = 'C';
    printf("After: %s\n", motto);
    return 0;
}
