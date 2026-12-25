#include <stdio.h>
#include <stdlib.h>

#include "fault.h"
#include "menu.h"



int main(const int argc, char *argv[])
{
    unsigned long failures_checked = 0;

    if (argc != 2) {
        fprintf(stderr, "usage: %s MENU_FILE\n", argv[0]);
        return EXIT_FAILURE;
    }

    for (unsigned long number = 1; ; number++) {
        menu_t menu;
        load_error_t error;

        fault_fail_at(number);

        const status_t status = menu_load(argv[1], &menu, &error);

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
