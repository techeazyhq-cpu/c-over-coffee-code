#include <stdio.h>

int main(void)
{
    const int cup_limit = 4;

    printf("Limit: %d cups\n", cup_limit);
    cup_limit = 6;
    printf("New limit: %d cups\n", cup_limit);
    return 0;
}
