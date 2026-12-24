#include <stdio.h>

double add_tip(const double bill, const double tip)
{
    double total = bill;

    total += tip;
    printf("  inside add_tip: bill = %.2f, total = %.2f\n", bill, total);
    return total;
}

int main(void)
{
    const double bill = 20.00;

    printf("before the call: bill = %.2f\n", bill);
    add_tip(bill, 3.00);
    printf("after the call (result ignored): bill = %.2f\n", bill);

    const double total = add_tip(bill, 3.00);
    printf("after the call (result kept): total = %.2f\n", total);
    return 0;
}
