#include "report.h"

#include <stdio.h>

#include "menu.h"
#include "money.h"

#define PRICE_TEXT_SIZE 16

void report_print_menu(void)
{
    char price[PRICE_TEXT_SIZE];

    puts("Menu:");
    for (size_t i = 0; i < menu_size(); i++) {
        money_format(price, sizeof price, menu_price_cents(i));
        printf("  %-10s %6s\n", menu_name(i), price);
    }
}
