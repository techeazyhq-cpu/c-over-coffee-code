#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fault.h"
#include "menu.h"

#define DEFAULT_MENU "big_menu.txt"
#define STICKY_FLAG "--from-n-onward"

int main(const int argc, char *argv[])
{
    const char *const path = (argc > 1) ? argv[1] : DEFAULT_MENU;
    const int sticky = (argc > 2) && strcmp(argv[2], STICKY_FLAG) == 0;
    unsigned long failures_checked = 0;

    for (unsigned long number = 1; ; number++) {
        menu_t menu;
        load_error_t error;

        if (sticky) {
            fault_fail_from(number);
        } else {
            fault_fail_at(number);
        }

        const status_t status = menu_load(path, &menu, &error);

        if (status == STATUS_OK) {
            printf("call %lu was never reached: the load worked\n", number);
            menu_free(&menu);
            break;
        }
        if (status != STATUS_NO_MEMORY || menu.items != NULL) {
            printf("call %lu: unexpected result: %s\n", number,
                   status_text(status));
            return EXIT_FAILURE;
        }
        failures_checked++;
    }
    printf("checked %lu failing allocations (%s): every one returned "
           "STATUS_NO_MEMORY\n", failures_checked,
           sticky ? "failing from N onward" : "failing only call N");
    return EXIT_SUCCESS;
}
