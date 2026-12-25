#include <stdio.h>

#include "config.h"
#include "config.h" /* the include guard makes the second one harmless */

#define CENTS_PER_UNIT 100

static void print_money(const char *const label, const int cents)
{
    printf("%-6s %s%d.%02d\n", label, CURRENCY_SIGN, cents / CENTS_PER_UNIT,
           cents % CENTS_PER_UNIT);
}

int main(void)
{
    const int price_cents = 1850;
    const int tax_cents = price_cents * TAX_PERCENT / 100;

    print_money("price", price_cents);
    print_money("tax", tax_cents);
    print_money("total", price_cents + tax_cents);
    return 0;
}
