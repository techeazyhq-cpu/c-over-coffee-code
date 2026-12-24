#include <stdio.h>

void bump(int *slip)
{
    *slip = *slip + 1;
    slip = NULL;
}

int main(void)
{
    int cups = 10;
    int *cups_slip = &cups;

    bump(&cups);
    bump(cups_slip);
    printf("%d\n", cups);
    printf("%s\n", cups_slip == NULL ? "blank" : "still points");
    return 0;
}
