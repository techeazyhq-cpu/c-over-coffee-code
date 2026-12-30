#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

#include "menu.h"

typedef struct {
    const char *path;
    status_t status;
    size_t line_number;
} expectation_t;

int main(void)
{
    const expectation_t table[] = {
        { "good_menu.txt", STATUS_OK, 0 },
        { "invalid_comma.txt", STATUS_MISSING_COMMA, 2 },
        { "invalid_decimals.txt", STATUS_TOO_MANY_DECIMALS, 2 },
        { "invalid_long.txt", STATUS_LINE_TOO_LONG, 2 },
        { "invalid_name.txt", STATUS_NAME_TOO_LONG, 2 },
        { "invalid_price.txt", STATUS_INVALID_CHARACTER, 2 },
        { "neg.txt", STATUS_PRICE_NEGATIVE, 2 },
        { "dup.txt", STATUS_DUPLICATE_NAME, 3 },
        { "empty.txt", STATUS_EMPTY_MENU, 0 },
        { "no_such_file.txt", STATUS_CANNOT_OPEN, 0 },
    };
    int failures = 0;

    for (size_t i = 0; i < sizeof table / sizeof table[0]; i++) {
        menu_t menu;
        load_error_t error;
        const status_t status = menu_load(table[i].path, &menu, &error);
        const int status_ok = (status == table[i].status);
        const int line_ok = (status == STATUS_OK)
                            || (error.line_number == table[i].line_number);
        const int clean_ok = (status == STATUS_OK) || (menu.items == NULL);
        const int good = status_ok && line_ok && clean_ok;

        printf("%-18s %-45s line %zu  %s\n", table[i].path, status_text(status),
               (status == STATUS_OK) ? 0 : error.line_number,
               good ? "ok" : "UNEXPECTED");
        if (!good) {
            failures++;
        }
        if (status == STATUS_OK) {
            menu_free(&menu);
        }
    }
    printf("%d unexpected\n", failures);
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
