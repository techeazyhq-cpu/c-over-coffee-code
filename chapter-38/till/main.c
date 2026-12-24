#include <stdio.h>
#include <string.h>

#include "bill.h"
#include "log.h"
#include "menu.h"
#include "money.h"

#define PRICE_TEXT_SIZE 16

static void print_menu(void)
{
    char price[PRICE_TEXT_SIZE];

    puts("Menu:");
    for (size_t i = 0; i < menu_size(); i++) {
        money_format(price, sizeof price, menu_price_cents(i));
        printf("  %-10s %6s\n", menu_name(i), price);
    }
}

static bool order_item(const char name[])
{
    size_t index = 0;
    char price[PRICE_TEXT_SIZE];

    if (!menu_find(name, &index)) {
        fprintf(stderr, "cafe_till: '%s' is not on the menu\n", name);
        return false;
    }
    if (!bill_add(menu_price_cents(index))) {
        return false;
    }
    money_format(price, sizeof price, menu_price_cents(index));
    printf("  %-10s %6s\n", menu_name(index), price);
    return true;
}

int main(const int argc, char *const argv[])
{
    int first_item = 1;
    int failures = 0;
    char total[PRICE_TEXT_SIZE];

    if (argc > 1 && strcmp(argv[1], "-v") == 0) {
        log_verbose = true;
        first_item = 2;
    }
    if (argc <= first_item) {
        print_menu();
        return 0;
    }
    puts("Receipt:");
    for (int i = first_item; i < argc; i++) {
        if (!order_item(argv[i])) {
            failures++;
        }
    }
    money_format(total, sizeof total, bill_total_cents());
    printf("  Lines: %d, total: %s\n", bill_line_count(), total);
    return failures == 0 ? 0 : 1;
}
