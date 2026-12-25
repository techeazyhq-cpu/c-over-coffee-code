#include "report.h"

#include <stdlib.h>
#include <string.h>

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

report_line_t *report_create(const menu_t *const menu,
                             const long *const quantities,
                             size_t *const out_count)
{
    const size_t items = menu_count(menu);
    report_line_t *const lines = malloc(items * sizeof *lines);
    if (lines == NULL) {
        return NULL;
    }

    size_t count = 0;
    for (size_t i = 0; i <= items; i++) {
        if (quantities[i] > 0) {
            const menu_item_t *const item = menu_at(menu, i);
            lines[count].item = item;
            lines[count].quantity = quantities[i];
            lines[count].revenue_cents = quantities[i] * item->price_cents;
            count++;
        }
    }

    qsort(lines, count, sizeof *lines, compare_lines);
    *out_count = count;
    return lines;
}

long report_total_cents(const report_line_t *const lines, const size_t count)
{
    long total = 0;
    for (size_t i = 0; i < count; i++) {
        total += lines[i].revenue_cents;
    }
    return total;
}

static void print_money(FILE *const out, const long cents)
{
    fprintf(out, "%6ld.%02ld", cents / 100, cents % 100);
}

void report_print(FILE *const out, const report_line_t *const lines,
                  const size_t count, const size_t top)
{
    const size_t shown = count < top ? count : top;

    fprintf(out, "%-4s %-20s %5s %10s\n", "rank", "item", "cups", "revenue");
    for (size_t i = 0; i < shown; i++) {
        fprintf(out, "%-4zu %-20s %5ld ", i + 1, lines[i].item->name,
                lines[i].quantity);
        print_money(out, lines[i].revenue_cents);
        fputc('\n', out);
    }
    fprintf(out, "%-4s %-20s %5s ", "", "TOTAL (all items)", "");
    print_money(out, report_total_cents(lines, count));
    fputc('\n', out);
}
