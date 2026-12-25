#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bill.h"
#include "log.h"
#include "menu.h"
#include "receipt.h"
#include "report.h"

static bool order_item(const char name[])
{
    size_t index = 0;

    if (!menu_find(name, &index)) {
        fprintf(stderr, "cafe_till: '%s' is not on the menu\n", name);
        return false;
    }
    return bill_add(menu_price_cents(index));
}

int main(const int argc, char *const argv[])
{
    int first_item = 1;
    int failures = 0;
    int discount_percent = 0;

    if (argc > first_item && strcmp(argv[first_item], "-v") == 0) {
        log_verbose = true;
        first_item++;
    }
    if (argc > first_item + 1 && strcmp(argv[first_item], "-d") == 0) {
        discount_percent = atoi(argv[first_item + 1]);
        first_item += 2;
    }
    if (argc <= first_item) {
        report_print_menu();
        return 0;
    }
    puts("Receipt:");
    for (int i = first_item; i < argc; i++) {
        if (!order_item(argv[i])) {
            failures++;
        }
    }
    if (discount_percent != 0 && !bill_discount_percent(discount_percent)) {
        fprintf(stderr, "cafe_till: bad discount %d\n", discount_percent);
        failures++;
    }
    receipt_print();
    return failures == 0 ? 0 : 1;
}
