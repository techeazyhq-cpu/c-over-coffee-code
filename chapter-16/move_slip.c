#include <stdio.h>

void move_slip(int *slip, int *other_house)
{
    slip = other_house;
    *slip = 99;
}

int main(void)
{
    int cups = 3;
    int mugs = 5;
    int *cups_slip = &cups;

    move_slip(cups_slip, &mugs);

    printf("cups = %d\n", cups);
    printf("mugs = %d\n", mugs);
    printf("cups_slip still leads to cups? %s\n", cups_slip == &cups ? "yes" : "no");
    return 0;
}
