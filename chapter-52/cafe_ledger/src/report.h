#ifndef REPORT_H
#define REPORT_H

#include <stdio.h>

#include "menu.h"

typedef struct {
    const menu_item_t *item;
    long quantity;
    long revenue_cents;
} report_line_t;

/* Builds one line for every item that sold at least one cup, best seller
   first. The caller owns the result and must free() it. Returns NULL when
   memory runs out. *out_count tells how many lines there are. */
report_line_t *report_create(const menu_t *const menu,
                             const long *const quantities,
                             size_t *const out_count);

long report_total_cents(const report_line_t *const lines, const size_t count);

/* Prints at most `top` lines, then the total of ALL lines. */
void report_print(FILE *const out, const report_line_t *const lines,
                  const size_t count, const size_t top);

#endif
