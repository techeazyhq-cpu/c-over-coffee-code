#include <stdio.h>

void add_tip(const double bill, const double tip)
{
    bill += tip;
    printf("Total: %.2f\n", bill);
}

int main(void)
{
    add_tip(20.00, 3.00);
    return 0;
}
