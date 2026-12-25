#ifndef MENU_H
#define MENU_H

#include <stddef.h>

#include "status.h"

#define MENU_NAME_SIZE 16
#define MENU_MAX_PROBLEMS 10

typedef struct {
    char name[MENU_NAME_SIZE];
    int price_cents;
    size_t line_number;  /* where the drink was written in the file */
} menu_item_t;

typedef struct {
    menu_item_t *items;
    size_t count;
} menu_t;

/* Where and why a load failed. Filled in only when menu_load fails. */
typedef struct {
    size_t line_number;  /* 0 when the failure is not about one line */
    size_t first_line;   /* for STATUS_DUPLICATE_NAME: the earlier line */
    int saved_errno;     /* 0 when the failure did not come from the system */
} load_error_t;

/* One problem found in one line. */
typedef struct {
    size_t line_number;
    status_t status;
} line_problem_t;

/* Up to MENU_MAX_PROBLEMS problems; 'skipped' counts the ones we could not keep. */
typedef struct {
    line_problem_t problems[MENU_MAX_PROBLEMS];
    size_t count;
    size_t skipped;
} load_report_t;

/*
 * Reads lines such as "coffee,2.50" from the file at 'path'.
 * Blank lines and lines that start with '#' are skipped.
 * On success, returns STATUS_OK and the caller owns out_menu->items
 * (release it with menu_free). A menu with no drinks is an error.
 * On failure, returns a status, fills *out_error, and leaves *out_menu
 * empty, so there is nothing to free.
 */
NODISCARD status_t menu_load(const char path[], menu_t *const out_menu,
                             load_error_t *const out_error);

/*
 * Like menu_load, but a bad line does not stop the load: the problem is
 * recorded in *out_report (up to MENU_MAX_PROBLEMS) and the next line is read.
 * Returns STATUS_BAD_FILE when any line was bad. Other failures (cannot open,
 * out of memory) stop at once and return their own status.
 */
NODISCARD status_t menu_load_all(const char path[], menu_t *const out_menu,
                                 load_report_t *const out_report,
                                 load_error_t *const out_error);

/* Looks up a drink by name. STATUS_NOT_FOUND when it is not on the menu. */
NODISCARD status_t menu_find(const menu_t *const menu, const char name[],
                             int *const out_price);

/* Writes the menu in the same format, safely (temporary file, then rename). */
NODISCARD status_t menu_save(const char path[], const menu_t *const menu,
                             load_error_t *const out_error);

void menu_free(menu_t *const menu);

/* Prints one helpful line on stderr, e.g. "menu.txt:3: the line needs ...". */
void menu_print_error(const char program[], const char path[],
                      const status_t status, const load_error_t *const error);

void menu_print_report(const char program[], const char path[],
                       const load_report_t *const report);

#endif /* MENU_H */
