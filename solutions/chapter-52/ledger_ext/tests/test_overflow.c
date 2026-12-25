/* Unit test for the overflow checks in report_create.
   Build and run with:  make test-overflow */
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#include "menu.h"
#include "report.h"

static int failures = 0;

static void expect(const char name[const], const report_status_t got,
                   const report_status_t wanted)
{
    const int ok = got == wanted;

    printf("%s  %s (status %d, wanted %d)\n", ok ? "PASS" : "FAIL", name,
           (int)got, (int)wanted);
    if (!ok) {
        failures++;
    }
}

int main(const int argc, const char *const argv[])
{
    menu_t *menu = NULL;
    size_t error_line = 0;

    if (argc != 2 || menu_load(argv[1], &menu, &error_line) != MENU_OK) {
        fprintf(stderr, "usage: %s MENU_FILE\n", argv[0]);
        return 2;
    }
    const size_t items = menu_count(menu);
    long *const quantities = calloc(items, sizeof *quantities);
    report_line_t *lines = NULL;
    size_t count = 0;

    if (quantities == NULL) {
        return 2;
    }

    quantities[0] = 1000;
    expect("small order", report_create(menu, quantities, &lines, &count),
           REPORT_OK);
    free(lines);

    const int price = menu_at(menu, 0)->price_cents;
    quantities[0] = LONG_MAX / price;                    /* the largest that fits */
    expect("largest quantity that fits",
           report_create(menu, quantities, &lines, &count), REPORT_OK);
    free(lines);

    quantities[0] = LONG_MAX / price + 1;                /* one more cup */
    expect("quantity * price overflows",
           report_create(menu, quantities, &lines, &count), REPORT_ERR_OVERFLOW);

    quantities[0] = LONG_MAX / price;                    /* two items add up too far */
    quantities[1] = LONG_MAX / menu_at(menu, 1)->price_cents;
    expect("total overflows",
           report_create(menu, quantities, &lines, &count), REPORT_ERR_OVERFLOW);

    free(quantities);
    menu_destroy(menu);
    printf("%d failure(s)\n", failures);
    return failures == 0 ? 0 : 1;
}
