#include <stdio.h>

/* Broken on purpose: the function swaps its own copies. */
void swap_copies(int first, int second)
{
    const int held = first;

    first = second;
    second = held;
    printf("  inside swap_copies: first = %d, second = %d\n", first, second);
}

int main(void)
{
    int morning_cups = 3;
    int evening_cups = 8;

    printf("before: morning = %d, evening = %d\n", morning_cups, evening_cups);
    swap_copies(morning_cups, evening_cups);
    printf("after:  morning = %d, evening = %d\n", morning_cups, evening_cups);
    return 0;
}
