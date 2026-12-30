#ifndef SALES_H
#define SALES_H

#include <stddef.h>

#include "menu.h"

#define QUANTITY_MIN 1
#define QUANTITY_MAX 1000

typedef enum {
    SALES_OK,
    SALES_ERR_OPEN
} sales_status_t;

typedef struct {
    size_t good_lines;
    size_t skipped_lines;
} sales_summary_t;

/* Called once for every sales line that cannot be used.
   The library reports; the caller decides what to do (callback). */
typedef void (*skipped_line_fn_t)(const size_t line_number,
                                  const char *const text,
                                  void *const context);

/* Adds the quantities from the sales file to quantities[], which has one
   slot per menu item, in menu order. */
sales_status_t sales_tally(const char *const path, const menu_t *const menu,
                           long *const quantities,
                           sales_summary_t *const summary,
                           const skipped_line_fn_t on_skipped_line,
                           void *const context);

#endif
