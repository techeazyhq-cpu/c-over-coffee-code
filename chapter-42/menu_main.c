#include <stdio.h>
#include <stdlib.h>

#include "menu.h"

#define EXIT_FILE_PROBLEM 2

int main(const int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s MENU_FILE\n", argv[0]);
        return EXIT_FAILURE;
    }

    menu_t menu;
    load_error_t error;
    const status_t status = menu_load(argv[1], &menu, &error);

    if (status != STATUS_OK) {
        menu_print_error(argv[0], argv[1], status, &error);
        return EXIT_FILE_PROBLEM;
    }

    for (size_t i = 0; i < menu.count; i++) {
        const menu_item_t *const item = &menu.items[i];

        printf("%-15s %3d.%02d\n", item->name, item->price_cents / 100,
               item->price_cents % 100);
    }
    printf("%zu items\n", menu.count);
    menu_free(&menu);
    return EXIT_SUCCESS;
}
