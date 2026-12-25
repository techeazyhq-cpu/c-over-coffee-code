#include "receipt.h"

#include <stdio.h>

#include "bill.h"
#include "money.h"

#define PRICE_TEXT_SIZE 16

static void print_line(const int number, const int cents)
{
    char price[PRICE_TEXT_SIZE];

    money_format(price, sizeof price, cents);
    printf("  line %2d %8s\n", number, price);
}

void receipt_print(void)
{
    char total[PRICE_TEXT_SIZE];

    for (int i = 0; i < bill_line_count(); i++) {
        print_line(i + 1, bill_line_cents((size_t)i));
    }
    money_format(total, sizeof total, bill_total_cents());
    printf("  total    %8s\n", total);
}
