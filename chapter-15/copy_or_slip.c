#include <stdio.h>

int main(void)
{
    int cups = 3;
    int copy_of_cups = cups;
    int *slip = &cups;

    cups = 7;

    printf("cups         = %d\n", cups);
    printf("copy_of_cups = %d\n", copy_of_cups);
    printf("*slip        = %d\n", *slip);
    return 0;
}
