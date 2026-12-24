#include <stdio.h>

const int cup_limit = 4;

int main(void)
{
    int *limit_slip = (int *)&cup_limit;

    printf("Limit: %d\n", cup_limit);
    *limit_slip = 6;
    printf("New limit: %d\n", cup_limit);
    return 0;
}
