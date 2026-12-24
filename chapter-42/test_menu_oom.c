#include <stdio.h>
#include <stdlib.h>

#include "fault.h"
#include "menu.h"

#define BIG_MENU "big_menu.txt"

int main(void)
{
    unsigned long failures_checked = 0;

    for (unsigned long number = 1; ; number++) {
        menu_t menu;
        load_error_t error;

        fault_fail_at(number);

        const status_t status = menu_load(BIG_MENU, &menu, &error);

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
    printf("checked %lu failing allocations: every one returned "
           "STATUS_NO_MEMORY\n", failures_checked);
    return EXIT_SUCCESS;
}
