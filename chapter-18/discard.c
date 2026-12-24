#include <stdio.h>

void add_cup(int *const cups_slip)
{
    *cups_slip = *cups_slip + 1;
}

int main(void)
{
    const int cups = 3;

    add_cup(&cups);
    printf("Cups: %d\n", cups);
    return 0;
}
