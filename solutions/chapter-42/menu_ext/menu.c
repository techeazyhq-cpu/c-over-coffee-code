#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "menu.h"
#include "money.h"

#define LINE_SIZE 80
#define FIRST_CAPACITY 4
#define COMMENT_MARK '#'

static status_t split_line(char line[], char **const out_name,
                           char **const out_price)
{
    char *const comma = strchr(line, ',');

    if (comma == NULL) {
        return STATUS_MISSING_COMMA;
    }
    *comma = '\0';
    if (strlen(line) >= MENU_NAME_SIZE) {
        return STATUS_NAME_TOO_LONG;
    }
    *out_name = line;
    *out_price = comma + 1;
    return STATUS_OK;
}

static status_t read_item(char line[], const size_t line_number,
                          menu_item_t *const out_item)
{
    char *name = NULL;
    char *price_text = NULL;
    int price_cents = 0;

    status_t status = split_line(line, &name, &price_text);

    if (status != STATUS_OK) {
        return status;
    }
    status = parse_cents(price_text, &price_cents);
    if (status != STATUS_OK) {
        return status;
    }
    strcpy(out_item->name, name);
    out_item->price_cents = price_cents;
    out_item->line_number = line_number;
    return STATUS_OK;
}

static const menu_item_t *find_item(const menu_t *const menu, const char name[])
{
    for (size_t i = 0; i < menu->count; i++) {
        if (strcmp(menu->items[i].name, name) == 0) {
            return &menu->items[i];
        }
    }
    return NULL;
}

static status_t make_room(menu_t *const menu, size_t *const capacity)
{
    if (menu->count < *capacity) {
        return STATUS_OK;
    }

    const size_t new_capacity =
        (*capacity == 0) ? FIRST_CAPACITY : *capacity * 2;
    menu_item_t *const bigger =
        realloc(menu->items, new_capacity * sizeof *bigger);

    if (bigger == NULL) {
        return STATUS_NO_MEMORY;    /* menu->items is still valid */
    }
    menu->items = bigger;
    *capacity = new_capacity;
    return STATUS_OK;
}

status_t menu_load(const char path[], menu_t *const out_menu,
                   load_error_t *const out_error)
{
    status_t status = STATUS_OK;
    FILE *input = NULL;
    menu_t menu = { NULL, 0 };
    size_t capacity = 0;
    size_t line_number = 0;
    char line[LINE_SIZE];

    out_menu->items = NULL;
    out_menu->count = 0;
    out_error->line_number = 0;
    out_error->first_line = 0;
    out_error->saved_errno = 0;

    input = fopen(path, "r");
    if (input == NULL) {
        out_error->saved_errno = errno;
        status = STATUS_CANNOT_OPEN;
        goto cleanup;
    }

    while (fgets(line, sizeof line, input) != NULL) {
        line_number++;
        if (strchr(line, '\n') == NULL && !feof(input)) {
            status = STATUS_LINE_TOO_LONG;
            out_error->line_number = line_number;
            goto cleanup;
        }
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0' || line[0] == COMMENT_MARK) {
            continue;
        }
        status = make_room(&menu, &capacity);
        if (status != STATUS_OK) {
            goto cleanup;
        }
        status = read_item(line, line_number, &menu.items[menu.count]);
        if (status == STATUS_OK) {
            const menu_item_t *const earlier =
                find_item(&menu, menu.items[menu.count].name);

            if (earlier != NULL) {
                status = STATUS_DUPLICATE_NAME;
                out_error->first_line = earlier->line_number;
            }
        }
        if (status != STATUS_OK) {
            out_error->line_number = line_number;
            goto cleanup;
        }
        menu.count++;
    }
    if (ferror(input)) {
        out_error->saved_errno = errno;
        status = STATUS_READ_ERROR;
    } else if (menu.count == 0) {
        status = STATUS_EMPTY_MENU;
    }

cleanup:
    if (input != NULL) {
        fclose(input);
    }
    if (status == STATUS_OK) {
        *out_menu = menu;           /* hand the array over to the caller */
    } else {
        free(menu.items);
    }
    return status;
}

void menu_free(menu_t *const menu)
{
    free(menu->items);
    menu->items = NULL;
    menu->count = 0;
}

#define TEMP_SUFFIX ".tmp"
#define PATH_SIZE 256

status_t menu_find(const menu_t *const menu, const char name[],
                   int *const out_price)
{
    const menu_item_t *const item = find_item(menu, name);

    if (item == NULL) {
        return STATUS_NOT_FOUND;
    }
    *out_price = item->price_cents;
    return STATUS_OK;
}

status_t menu_save(const char path[], const menu_t *const menu,
                   load_error_t *const out_error)
{
    status_t status = STATUS_OK;
    FILE *output = NULL;
    char temp_path[PATH_SIZE];

    out_error->line_number = 0;
    out_error->first_line = 0;
    out_error->saved_errno = 0;

    if (snprintf(temp_path, sizeof temp_path, "%s%s", path, TEMP_SUFFIX)
        >= (int)sizeof temp_path) {
        return STATUS_NAME_TOO_LONG;
    }

    output = fopen(temp_path, "w");
    if (output == NULL) {
        out_error->saved_errno = errno;
        return STATUS_CANNOT_OPEN;
    }

    for (size_t i = 0; i < menu->count; i++) {
        const menu_item_t *const item = &menu->items[i];

        if (fprintf(output, "%s,%d.%02d\n", item->name,
                    item->price_cents / 100, item->price_cents % 100) < 0) {
            out_error->saved_errno = errno;
            status = STATUS_WRITE_ERROR;
            goto cleanup;
        }
    }

    const int close_result = fclose(output);

    output = NULL;                  /* closed: cleanup must not close again */
    if (close_result != 0) {
        out_error->saved_errno = errno;
        status = STATUS_WRITE_ERROR;
        goto cleanup;
    }
    if (rename(temp_path, path) != 0) {
        out_error->saved_errno = errno;
        status = STATUS_WRITE_ERROR;
    }

cleanup:
    if (output != NULL) {
        fclose(output);
    }
    if (status != STATUS_OK) {
        remove(temp_path);          /* never leave a half-written file */
    }
    return status;
}

static void add_problem(load_report_t *const report, const size_t line_number,
                        const status_t status)
{
    if (report->count < MENU_MAX_PROBLEMS) {
        report->problems[report->count].line_number = line_number;
        report->problems[report->count].status = status;
        report->count++;
    } else {
        report->skipped++;
    }
}

status_t menu_load_all(const char path[], menu_t *const out_menu,
                       load_report_t *const out_report,
                       load_error_t *const out_error)
{
    status_t status = STATUS_OK;
    FILE *input = NULL;
    menu_t menu = { NULL, 0 };
    size_t capacity = 0;
    size_t line_number = 0;
    char line[LINE_SIZE];

    out_menu->items = NULL;
    out_menu->count = 0;
    out_report->count = 0;
    out_report->skipped = 0;
    out_error->line_number = 0;
    out_error->first_line = 0;
    out_error->saved_errno = 0;

    input = fopen(path, "r");
    if (input == NULL) {
        out_error->saved_errno = errno;
        status = STATUS_CANNOT_OPEN;
        goto cleanup;
    }

    while (fgets(line, sizeof line, input) != NULL) {
        line_number++;
        if (strchr(line, '\n') == NULL && !feof(input)) {
            add_problem(out_report, line_number, STATUS_LINE_TOO_LONG);
            int letter = 0;

            while ((letter = fgetc(input)) != EOF && letter != '\n') {
                /* skip the rest of the long line */
            }
            continue;
        }
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0' || line[0] == COMMENT_MARK) {
            continue;
        }
        status = make_room(&menu, &capacity);
        if (status != STATUS_OK) {
            goto cleanup;
        }
        status_t line_status = read_item(line, line_number, &menu.items[menu.count]);

        if (line_status == STATUS_OK
            && find_item(&menu, menu.items[menu.count].name) != NULL) {
            line_status = STATUS_DUPLICATE_NAME;
        }
        if (line_status != STATUS_OK) {
            add_problem(out_report, line_number, line_status);
            continue;
        }
        menu.count++;
    }
    if (ferror(input)) {
        out_error->saved_errno = errno;
        status = STATUS_READ_ERROR;
    } else if (out_report->count > 0) {
        status = STATUS_BAD_FILE;
    }

cleanup:
    if (input != NULL) {
        fclose(input);
    }
    if (status == STATUS_OK) {
        *out_menu = menu;
    } else {
        free(menu.items);
    }
    return status;
}

void menu_print_error(const char program[], const char path[],
                      const status_t status, const load_error_t *const error)
{
    fprintf(stderr, "%s: ", program);
    if (status == STATUS_DUPLICATE_NAME) {
        fprintf(stderr, "%s:%zu: %s (first seen on line %zu)\n", path,
                error->line_number, status_text(status), error->first_line);
    } else if (error->line_number > 0) {
        fprintf(stderr, "%s:%zu: %s\n", path, error->line_number,
                status_text(status));
    } else if (error->saved_errno != 0) {
        fprintf(stderr, "%s: %s: %s\n", path, status_text(status),
                strerror(error->saved_errno));
        if (status == STATUS_CANNOT_OPEN && error->saved_errno == ENOENT) {
            fprintf(stderr, "%s: check the path, or create the file\n",
                    program);
        }
    } else {
        fprintf(stderr, "%s: %s\n", path, status_text(status));
    }
}

void menu_print_report(const char program[], const char path[],
                       const load_report_t *const report)
{
    for (size_t i = 0; i < report->count; i++) {
        fprintf(stderr, "%s: %s:%zu: %s\n", program, path,
                report->problems[i].line_number,
                status_text(report->problems[i].status));
    }
    if (report->skipped > 0) {
        fprintf(stderr, "%s: %s: and %zu more problems\n", program, path,
                report->skipped);
    }
}
