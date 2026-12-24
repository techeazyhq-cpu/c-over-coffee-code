#include <stdio.h>

int main(void)
{
    int cups = 3;
    int *first_slip = &cups;
    int *second_slip = first_slip;

    *second_slip = 9;

    printf("cups          = %d\n", cups);
    printf("*first_slip   = %d\n", *first_slip);
    printf("*second_slip  = %d\n", *second_slip);
    printf("same house?   %s\n", first_slip == second_slip ? "yes" : "no");
    return 0;
}
