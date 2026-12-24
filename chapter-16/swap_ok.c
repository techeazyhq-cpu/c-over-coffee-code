#include <stdio.h>

void swap_ints(int *first_slip, int *second_slip)
{
    const int held = *first_slip;

    *first_slip = *second_slip;
    *second_slip = held;
}

int main(void)
{
    int morning_cups = 3;
    int evening_cups = 8;

    printf("before: morning = %d, evening = %d\n", morning_cups, evening_cups);
    swap_ints(&morning_cups, &evening_cups);
    printf("after:  morning = %d, evening = %d\n", morning_cups, evening_cups);
    return 0;
}
