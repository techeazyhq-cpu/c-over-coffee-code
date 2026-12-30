#include "sales.h"

#include <stdio.h>
#include <string.h>

#include "text.h"

#define LINE_SIZE 128

/* A sales line looks like:  iced latte 3   (item name, a space, quantity) */
static bool sales_parse_line(const menu_t *const menu, const char *const line,
                             long *const out_index, long *const out_quantity)
{
    const char *const last_space = strrchr(line, ' ');
    if (last_space == NULL) {
        return false;
    }

    char name[ITEM_NAME_SIZE];
    const size_t name_length = (size_t)(last_space - line);
    if (name_length == 0 || name_length >= sizeof name) {
        return false;
    }
    memcpy(name, line, name_length);
    name[name_length] = '\0';

    const long index = menu_find(menu, name);
    if (index < 0) {
        return false;
    }
    if (!text_parse_long(last_space + 1, QUANTITY_MIN, QUANTITY_MAX,
                         out_quantity)) {
        return false;
    }
    *out_index = index;
    return true;
}

sales_status_t sales_tally(const char *const path, const menu_t *const menu,
                           long *const quantities,
                           sales_summary_t *const summary,
                           const skipped_line_fn_t on_skipped_line,
                           void *const context)
{
    FILE *const file = fopen(path, "r");
    if (file == NULL) {
        return SALES_ERR_OPEN;
    }

    summary->good_lines = 0;
    summary->skipped_lines = 0;

    char line[LINE_SIZE];
    size_t line_number = 0;
    line_status_t read_status = text_read_line(file, sizeof line, line);

    while (read_status != LINE_EOF) {
        line_number++;
        long index = 0;
        long quantity = 0;

        if (read_status == LINE_OK && text_is_skippable(line)) {
            /* blank line or comment: nothing to count */
        } else if (read_status == LINE_OK &&
                   sales_parse_line(menu, line, &index, &quantity)) {
            quantities[index] += quantity;
            summary->good_lines++;
        } else {
            summary->skipped_lines++;
            if (on_skipped_line != NULL) {
                on_skipped_line(line_number,
                            read_status == LINE_OK ? line : "(line too long)",
                            context);
            }
        }
        read_status = text_read_line(file, sizeof line, line);
    }

    fclose(file);
    return SALES_OK;
}
