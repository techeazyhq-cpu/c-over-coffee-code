#include "report.h"

#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define MIN_NAME_WIDTH 17         /* the width of "TOTAL (all items)" */

static int compare_lines(const void *const left, const void *const right)
{
    const report_line_t *const a = left;
    const report_line_t *const b = right;

    if (a->revenue_cents != b->revenue_cents) {
        /* biggest first */
        return a->revenue_cents < b->revenue_cents ? 1 : -1;
    }
    return strcmp(a->item->name, b->item->name); /* qsort is not stable */
}

/* True when quantity * price_cents fits in a long. Done BEFORE multiplying. */
static bool revenue_fits(const long quantity, const int price_cents)
{
    return price_cents <= 0 || quantity <= LONG_MAX / price_cents;
}

static bool sum_fits(const long total, const long amount)
{
    return amount <= LONG_MAX - total;     /* all amounts are positive */
}

report_status_t report_create(const menu_t *const menu,
                              const long *const quantities,
                              report_line_t **const out_lines,
                              size_t *const out_count)
{
    const size_t items = menu_count(menu);
    report_line_t *const lines = malloc(items * sizeof *lines);
    if (lines == NULL) {
        return REPORT_ERR_MEMORY;
    }

    size_t count = 0;
    long total = 0;
    for (size_t i = 0; i < items; i++) {
        if (quantities[i] > 0) {
            const menu_item_t *const item = menu_at(menu, i);

            if (!revenue_fits(quantities[i], item->price_cents)) {
                free(lines);
                return REPORT_ERR_OVERFLOW;
            }
            const long revenue = quantities[i] * item->price_cents;

            if (!sum_fits(total, revenue)) {
                free(lines);
                return REPORT_ERR_OVERFLOW;
            }
            total += revenue;
            lines[count].item = item;
            lines[count].quantity = quantities[i];
            lines[count].revenue_cents = revenue;
            count++;
        }
    }

    qsort(lines, count, sizeof *lines, compare_lines);
    *out_lines = lines;
    *out_count = count;
    return REPORT_OK;
}

long report_total_cents(const report_line_t *const lines, const size_t count)
{
    long total = 0;
    for (size_t i = 0; i < count; i++) {
        total += lines[i].revenue_cents;      /* report_create checked it */
    }
    return total;
}

/* ---- the table format ---- */

static void print_money(FILE *const out, const long cents)
{
    fprintf(out, "%6ld.%02ld", cents / 100, cents % 100);
}

static void table_header(FILE *const out, const report_view_t *const view)
{
    fprintf(out, "%-4s %-*s %5s %10s\n", "rank", (int)view->name_width, "item",
            "cups", "revenue");
}

static void table_line(FILE *const out, const report_view_t *const view,
                       const size_t rank, const report_line_t *const line)
{
    fprintf(out, "%-4zu %-*s %5ld ", rank, (int)view->name_width,
            line->item->name, line->quantity);
    print_money(out, line->revenue_cents);
    fputc('\n', out);
}

static void table_footer(FILE *const out, const report_view_t *const view,
                         const long total_cents)
{
    fprintf(out, "%-4s %-*s %5s ", "", (int)view->name_width,
            "TOTAL (all items)", "");
    print_money(out, total_cents);
    fputc('\n', out);
}

const report_format_t REPORT_TABLE = {table_header, table_line, table_footer};

/* ---- the CSV format ----
   Decision about commas: a name that contains a comma or a double quote is
   put in double quotes, and a double quote inside it is written twice
   (the rule of RFC 4180). Every reader of CSV understands it. */

static void csv_text(FILE *const out, const char text[const])
{
    if (strpbrk(text, ",\"") == NULL) {
        fputs(text, out);
        return;
    }
    fputc('"', out);
    for (const char *cursor = text; *cursor != '\0'; cursor++) {
        if (*cursor == '"') {
            fputc('"', out);
        }
        fputc(*cursor, out);
    }
    fputc('"', out);
}

static void csv_header(FILE *const out, const report_view_t *const view)
{
    (void)view;
    fputs("rank,item,cups,revenue_cents\n", out);
}

static void csv_line(FILE *const out, const report_view_t *const view,
                     const size_t rank, const report_line_t *const line)
{
    (void)view;
    fprintf(out, "%zu,", rank);
    csv_text(out, line->item->name);
    fprintf(out, ",%ld,%ld\n", line->quantity, line->revenue_cents);
}

static void csv_footer(FILE *const out, const report_view_t *const view,
                       const long total_cents)
{
    (void)view;
    fprintf(out, ",TOTAL (all items),,%ld\n", total_cents);
}

const report_format_t REPORT_CSV = {csv_header, csv_line, csv_footer};

/* ---- the JSON format: one array of objects, then the total ---- */

static void json_text(FILE *const out, const char text[const])
{
    fputc('"', out);
    for (const char *cursor = text; *cursor != '\0'; cursor++) {
        if (*cursor == '"' || *cursor == '\\') {
            fputc('\\', out);
        }
        fputc(*cursor, out);
    }
    fputc('"', out);
}

static void json_header(FILE *const out, const report_view_t *const view)
{
    (void)view;
    fputs("{\n  \"lines\": [", out);
}

static void json_line(FILE *const out, const report_view_t *const view,
                      const size_t rank, const report_line_t *const line)
{
    (void)view;
    fputs(rank == 1 ? "\n    " : ",\n    ", out);
    fprintf(out, "{\"rank\": %zu, \"item\": ", rank);
    json_text(out, line->item->name);
    fprintf(out, ", \"cups\": %ld, \"revenue_cents\": %ld}", line->quantity,
            line->revenue_cents);
}

static void json_footer(FILE *const out, const report_view_t *const view,
                        const long total_cents)
{
    (void)view;
    fprintf(out, "\n  ],\n  \"total_cents\": %ld\n}\n", total_cents);
}

const report_format_t REPORT_JSON = {json_header, json_line, json_footer};

void report_print(FILE *const out, const report_line_t *const lines,
                  const size_t count, const report_view_t *const view,
                  const report_format_t *const format)
{
    report_view_t used = *view;
    size_t shown = 0;

    if (used.name_width < MIN_NAME_WIDTH) {
        used.name_width = MIN_NAME_WIDTH;
    }
    format->header(out, &used);
    for (size_t i = 0; i < count && shown < used.top; i++) {
        if (lines[i].quantity >= used.min_quantity) {
            shown++;
            format->line(out, &used, shown, &lines[i]);
        }
    }
    format->footer(out, &used, report_total_cents(lines, count));
}
