#ifndef MENU_H
#define MENU_H

#include <stddef.h>

#include "status.h"

#define MENU_NAME_SIZE 16

typedef struct {
    char name[MENU_NAME_SIZE];
    int price_cents;
} menu_item_t;

typedef struct {
    menu_item_t *items;
    size_t count;
} menu_t;

/* Where and why a load failed. Filled in only when menu_load fails. */
typedef struct {
    size_t line_number;  /* 0 when the failure is not about one line */
    int saved_errno;     /* 0 when the failure did not come from the system */
} load_error_t;

/*
 * Reads lines such as "coffee,2.50" from the file at 'path'.
 * Blank lines and lines that start with '#' are skipped.
 * On success, returns STATUS_OK and the caller owns out_menu->items
 * (release it with menu_free).
 * On failure, returns a status, fills *out_error, and leaves *out_menu
 * empty, so there is nothing to free.
 */
NODISCARD status_t menu_load(const char path[], menu_t *const out_menu,
                             load_error_t *const out_error);

void menu_free(menu_t *const menu);

/* Prints one helpful line on stderr, e.g. "menu.txt:3: the line needs ...". */
void menu_print_error(const char program[], const char path[],
                      const status_t status, const load_error_t *const error);

#endif /* MENU_H */
