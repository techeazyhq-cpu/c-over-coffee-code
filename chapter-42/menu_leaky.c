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

static status_t read_item(char line[], menu_item_t *const out_item)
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
    return STATUS_OK;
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
        status = read_item(line, &menu.items[menu.count]);
        if (status != STATUS_OK) {
            out_error->line_number = line_number;
            goto cleanup;
        }
        menu.count++;
    }
    if (ferror(input)) {
        out_error->saved_errno = errno;
        status = STATUS_READ_ERROR;
    }

cleanup:
    if (input != NULL) {
        fclose(input);
    }
    if (status == STATUS_OK) {
        *out_menu = menu;           /* hand the array over to the caller */
    } else {
        /* left out on purpose: free(menu.items); */
    }
    return status;
}

void menu_free(menu_t *const menu)
{
    free(menu->items);
    menu->items = NULL;
    menu->count = 0;
}

void menu_print_error(const char program[], const char path[],
                      const status_t status, const load_error_t *const error)
{
    fprintf(stderr, "%s: ", program);
    if (error->line_number > 0) {
        fprintf(stderr, "%s:%zu: %s\n", path, error->line_number,
                status_text(status));
    } else if (error->saved_errno != 0) {
        fprintf(stderr, "%s: %s: %s\n", path, status_text(status),
                strerror(error->saved_errno));
    } else {
        fprintf(stderr, "%s: %s\n", path, status_text(status));
    }
}
