#include <stdio.h>
#include <stdlib.h>

#include "fault.h"
#include "menu.h"

int main(const int argc, char *argv[])
{
    if (argc != 2) {
        return EXIT_FAILURE;
    }
    menu_t menu;
    load_error_t error;

    fault_fail_at(0);
    const status_t status = menu_load(argv[1], &menu, &error);

    printf("%s: allocation calls = %lu\n", argv[1], fault_calls_so_far());
    if (status == STATUS_OK) {
        menu_free(&menu);
    }
    return 0;
}
