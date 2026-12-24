#include <stdio.h>

int main(void)
{
    int cups = 0;
    int *slip = &cups;

    printf("How many cups? ");
    scanf("%d", slip);
    printf("You asked for %d cups.\n", cups);
    return 0;
}
