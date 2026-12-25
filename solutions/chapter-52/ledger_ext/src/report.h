#ifndef REPORT_H
#define REPORT_H

#include <stdio.h>

#include "menu.h"

typedef struct {
    const menu_item_t *item;
    long quantity;
    long revenue_cents;
} report_line_t;

typedef enum {
    REPORT_OK,
    REPORT_ERR_MEMORY,
    REPORT_ERR_OVERFLOW        /* a revenue or the total does not fit a long */
} report_status_t;

/* Builds one line for every item that sold at least one cup, best seller
   first. On REPORT_OK the caller owns *out_lines and must free() it.
   Every multiplication and addition is checked before it is done. */
report_status_t report_create(const menu_t *const menu,
                              const long *const quantities,
                              report_line_t **const out_lines,
                              size_t *const out_count);

long report_total_cents(const report_line_t *const lines, const size_t count);

/* How a report looks. report_print knows the ORDER (header, lines, footer);
   a format knows the SHAPE. Table, CSV and JSON are three such formats. */
typedef struct {
    size_t top;                /* show at most this many lines */
    long   min_quantity;       /* hide items with fewer cups (the total
                                  still counts them) */
    size_t name_width;         /* width of the item column in the table */
} report_view_t;

typedef struct {
    void (*header)(FILE *const out, const report_view_t *const view);
    void (*line)(FILE *const out, const report_view_t *const view,
                 const size_t rank, const report_line_t *const line);
    void (*footer)(FILE *const out, const report_view_t *const view,
                   const long total_cents);
} report_format_t;

extern const report_format_t REPORT_TABLE;
extern const report_format_t REPORT_CSV;
extern const report_format_t REPORT_JSON;

/* Prints the lines that pass the view, then the footer with the total of
   ALL lines. */
void report_print(FILE *const out, const report_line_t *const lines,
                  const size_t count, const report_view_t *const view,
                  const report_format_t *const format);

#endif
