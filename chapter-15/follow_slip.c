#include <stdio.h>

int main(void)
{
    int cups = 3;
    int *slip = &cups;

    *slip = 5;
    printf("cups is now %d\n", cups);

    *slip = *slip + 1;
    printf("cups is now %d\n", cups);
    return 0;
}
