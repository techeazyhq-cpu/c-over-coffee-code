#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

#include "fault_fopen.h"
#include "menu.h"

#define GOOD_FILE "big_menu.txt"

static int check(const int condition, const char message[])
{
    if (!condition) {
        printf("FAILED: %s\n", message);
    }
    return condition;
}

int main(void)
{
    const int errors_to_try[] = { ENOENT, EACCES, EMFILE };
    int all_good = 1;

    for (size_t i = 0; i < sizeof errors_to_try / sizeof errors_to_try[0]; i++) {
        menu_t menu;
        load_error_t error;

        fault_fopen_fail_next(errors_to_try[i]);

        const status_t status = menu_load(GOOD_FILE, &menu, &error);

        all_good &= check(status == STATUS_CANNOT_OPEN, "status is STATUS_CANNOT_OPEN");
        all_good &= check(error.saved_errno == errors_to_try[i], "errno was saved");
        all_good &= check(menu.items == NULL && menu.count == 0, "nothing to free");
        menu_print_error("test", GOOD_FILE, status, &error);
    }

    menu_t menu;
    load_error_t error;
    const status_t status = menu_load(GOOD_FILE, &menu, &error);

    all_good &= check(status == STATUS_OK, "the next call works again");
    if (status == STATUS_OK) {
        menu_free(&menu);
    }
    puts(all_good ? "fopen failures: all checks passed" : "some checks failed");
    return all_good ? EXIT_SUCCESS : EXIT_FAILURE;
}
