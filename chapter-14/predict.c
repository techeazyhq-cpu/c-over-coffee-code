#include <stdio.h>

int level = 10;

int step(const int amount)
{
    static int total = 100;
    int level = 1;

    total += amount;
    level += amount;
    return total + level;
}

int main(void)
{
    printf("%d\n", step(1));
    printf("%d\n", step(2));
    printf("%d\n", step(3));
    printf("%d\n", level);
    return 0;
}
