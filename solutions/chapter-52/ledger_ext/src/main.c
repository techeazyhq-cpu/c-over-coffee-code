#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "menu.h"
#include "report.h"
#include "sales.h"
#include "text.h"

#define TOP_ALL 1000
#define MIN_CUPS_LIMIT 1000000
#define MAX_SALES_FILES 64

typedef enum {
    EXIT_OK = 0,
    EXIT_USAGE = 1,
    EXIT_MENU_PROBLEM = 2,
    EXIT_SALES_PROBLEM = 3,
    EXIT_SOME_LINES_SKIPPED = 4
} exit_code_t;

typedef enum {
    OPTION_TOP,
    OPTION_MIN_CUPS,
    OPTION_CSV,
    OPTION_JSON,
    OPTION_HELP
} option_id_t;

/* One table drives both the parser and the help text, so the --help output
   can never fall behind the options that really work. */
typedef struct {
    const char *flag;
    option_id_t id;
    const char *value_name;         /* NULL when the option has no value */
    const char *description;
} option_spec_t;

static const option_spec_t OPTION_SPECS[] = {
    {"--top", OPTION_TOP, "N", "show only the N best lines (1 to 1000)"},
    {"--min-cups", OPTION_MIN_CUPS, "N", "hide items with fewer than N cups"},
    {"--csv", OPTION_CSV, NULL, "print comma-separated lines"},
    {"--json", OPTION_JSON, NULL, "print JSON"},
    {"--help", OPTION_HELP, NULL, "show this text"},
};
#define OPTION_SPEC_COUNT (sizeof OPTION_SPECS / sizeof OPTION_SPECS[0])

typedef struct {
    const char *menu_path;
    const char *sales_paths[MAX_SALES_FILES];
    size_t sales_count;
    size_t top;
    long min_cups;
    const report_format_t *format;
    bool help;
} options_t;

static void print_usage(FILE *const out, const char *const program)
{
    fprintf(out, "usage: %s [options] MENU_FILE SALES_FILE...\n", program);
    fputs("options:\n", out);
    for (size_t i = 0; i < OPTION_SPEC_COUNT; i++) {
        const option_spec_t *const spec = &OPTION_SPECS[i];
        char left[32];

        snprintf(left, sizeof left, "%s%s%s", spec->flag,
                 spec->value_name != NULL ? " " : "",
                 spec->value_name != NULL ? spec->value_name : "");
        fprintf(out, "  %-14s %s\n", left, spec->description);
    }
}

static const option_spec_t *find_option(const char *const text)
{
    for (size_t i = 0; i < OPTION_SPEC_COUNT; i++) {
        if (strcmp(text, OPTION_SPECS[i].flag) == 0) {
            return &OPTION_SPECS[i];
        }
    }
    return NULL;
}

static bool apply_option(const option_spec_t *const spec, const char *const value,
                         options_t *const options)
{
    long number = 0;

    switch (spec->id) {
    case OPTION_TOP:
        if (!text_parse_long(value, 1, TOP_ALL, &number)) {
            return false;
        }
        options->top = (size_t)number;
        return true;
    case OPTION_MIN_CUPS:
        if (!text_parse_long(value, 1, MIN_CUPS_LIMIT, &number)) {
            return false;
        }
        options->min_cups = number;
        return true;
    case OPTION_CSV:
        options->format = &REPORT_CSV;
        return true;
    case OPTION_JSON:
        options->format = &REPORT_JSON;
        return true;
    case OPTION_HELP:
        options->help = true;
        return true;
    }
    return false;
}

static bool parse_options(const int argc, const char *const argv[],
                          options_t *const options)
{
    memset(options, 0, sizeof *options);
    options->top = TOP_ALL;
    options->min_cups = 0;
    options->format = &REPORT_TABLE;

    for (int i = 1; i < argc; i++) {
        const option_spec_t *const spec = find_option(argv[i]);

        if (spec != NULL) {
            const char *value = NULL;

            if (spec->value_name != NULL) {
                if (i + 1 >= argc) {
                    return false;
                }
                value = argv[++i];
            }
            if (!apply_option(spec, value, options)) {
                return false;
            }
        } else if (options->menu_path == NULL) {
            options->menu_path = argv[i];
        } else if (options->sales_count < MAX_SALES_FILES) {
            options->sales_paths[options->sales_count++] = argv[i];
        } else {
            return false;
        }
    }
    return options->help || (options->menu_path != NULL &&
                             options->sales_count >= 1);
}

/* The callback gets the name of the file that is being read as its context,
   so every skipped line says which file it came from. */
static void report_skipped_line(const size_t line_number, const char *const text,
                            void *const context)
{
    const char *const file_name = context;
    fprintf(stderr, "%s:%zu: skipped: \"%s\"\n", file_name, line_number, text);
}

static const char *report_status_text(const report_status_t status)
{
    return status == REPORT_ERR_OVERFLOW ? "the totals are too large"
                                         : "out of memory";
}

/* Reads every sales file into quantities[]. Returns the exit code. */
static exit_code_t tally_all_files(const options_t *const options,
                                   const menu_t *const menu,
                                   long *const quantities,
                                   sales_summary_t *const total)
{
    total->good_lines = 0;
    total->skipped_lines = 0;
    for (size_t i = 0; i < options->sales_count; i++) {
        sales_summary_t summary;

        if (sales_tally(options->sales_paths[i], menu, quantities, &summary,
                        report_skipped_line,
                        (void *)options->sales_paths[i]) != SALES_OK) {
            fprintf(stderr, "%s: cannot read the sales\n",
                    options->sales_paths[i]);
            return EXIT_SALES_PROBLEM;
        }
        total->good_lines += summary.good_lines;
        total->skipped_lines += summary.skipped_lines;
    }
    return EXIT_OK;
}

int main(const int argc, const char *const argv[])
{
    options_t options;
    if (!parse_options(argc, argv, &options)) {
        print_usage(stderr, argv[0]);
        return EXIT_USAGE;
    }
    if (options.help) {
        print_usage(stdout, argv[0]);
        return EXIT_OK;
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

    if (quantities == NULL) {
        fprintf(stderr, "out of memory\n");
        exit_code = EXIT_SALES_PROBLEM;
    } else if ((exit_code = tally_all_files(&options, menu, quantities,
                                            &summary)) == EXIT_OK) {
        report_line_t *lines = NULL;
        size_t count = 0;
        const report_status_t status =
            report_create(menu, quantities, &lines, &count);

        if (status != REPORT_OK) {
            fprintf(stderr, "%s\n", report_status_text(status));
            exit_code = EXIT_SALES_PROBLEM;
        } else {
            const report_view_t view = {
                .top = options.top,
                .min_quantity = options.min_cups,
                .name_width = menu_name_longest(menu),
            };
            report_print(stdout, lines, count, &view, options.format);
            /* the summary goes to stderr when stdout is a data format */
            FILE *const summary_out =
                options.format == &REPORT_TABLE ? stdout : stderr;
            fprintf(summary_out, "%zu sales lines counted, %zu skipped\n",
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
