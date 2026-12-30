#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "menu.h"
#include "report.h"
#include "sales.h"
#include "text.h"

#define TOP_ALL 1000

typedef enum {
    EXIT_OK = 0,
    EXIT_USAGE = 1,
    EXIT_MENU_PROBLEM = 2,
    EXIT_SALES_PROBLEM = 3,
    EXIT_SOME_LINES_SKIPPED = 4
} exit_code_t;

typedef struct {
    const char *menu_path;
    const char *sales_path;
    size_t top;
} options_t;

static void print_usage(const char *const program)
{
    fprintf(stderr, "usage: %s MENU_FILE SALES_FILE [--top N]\n", program);
}

static bool parse_options(const int argc, const char *const argv[],
                          options_t *const options)
{
    options->menu_path = NULL;
    options->sales_path = NULL;
    options->top = TOP_ALL;

    int positional = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--top") == 0) {
            long top = 0;
            const bool has_value = i + 1 < argc;
            if (!has_value || !text_parse_long(argv[i + 1], 1, TOP_ALL, &top)) {
                return false;
            }
            options->top = (size_t)top;
            i++;
        } else if (positional == 0) {
            options->menu_path = argv[i];
            positional++;
        } else if (positional == 1) {
            options->sales_path = argv[i];
            positional++;
        } else {
            return false;
        }
    }
    return positional == 2;
}

static void report_skipped_line(const size_t line_number,
                                const char *const text,
                                void *const context)
{
    const char *const file_name = context;
    fprintf(stderr, "%s:%zu: skipped: \"%s\"\n", file_name, line_number, text);
}

int main(const int argc, const char *const argv[])
{
    options_t options;
    if (!parse_options(argc, argv, &options)) {
        print_usage(argv[0]);
        return EXIT_USAGE;
    }

    menu_t *menu = NULL;
    size_t error_line = 0;
    const menu_status_t menu_status =
        menu_load(options.menu_path, &menu, &error_line);
    if (menu_status != MENU_OK) {
        fprintf(stderr, "%s: %s", options.menu_path,
                menu_status_text(menu_status));
        if (menu_status == MENU_ERR_FORMAT) {
            fprintf(stderr, " (line %zu)", error_line);
        }
        fputc('\n', stderr);
        return EXIT_MENU_PROBLEM;
    }

    int exit_code = EXIT_OK;
    long *const quantities = calloc(menu_count(menu), sizeof *quantities);
    sales_summary_t summary;
    if (quantities == NULL ||
        sales_tally(options.sales_path, menu, quantities, &summary,
                    report_skipped_line,
                    (void *)options.sales_path) != SALES_OK) {
        fprintf(stderr, "%s: cannot read the sales\n", options.sales_path);
        exit_code = EXIT_SALES_PROBLEM;
    } else {
        size_t count = 0;
        report_line_t *const lines = report_create(menu, quantities, &count);
        if (lines == NULL) {
            fprintf(stderr, "out of memory\n");
            exit_code = EXIT_SALES_PROBLEM;
        } else {
            report_print(stdout, lines, count, options.top);
            printf("%zu sales lines counted, %zu skipped\n",
                   summary.good_lines, summary.skipped_lines);
            if (summary.skipped_lines > 0) {
                exit_code = EXIT_SOME_LINES_SKIPPED;
            }
        }
        free(lines);
    }

    free(quantities);
    menu_destroy(menu);
    return exit_code;
}
