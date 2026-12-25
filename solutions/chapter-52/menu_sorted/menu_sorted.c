#include "menu.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "text.h"

#define LINE_SIZE 128
#define FIRST_CAPACITY 4

/* The items are kept SORTED BY NAME, so that menu_find can use a binary
   search. Everybody else sees the sorted order as "the menu order". */
struct menu {
    menu_item_t *items;
    size_t count;
    size_t capacity;
};

/* While loading we also remember the line number, to report duplicates. */
typedef struct {
    menu_item_t item;
    size_t line;
} entry_t;

static menu_t *menu_create(void)
{
    return calloc(1, sizeof(menu_t));
}

void menu_destroy(menu_t *const menu)
{
    if (menu == NULL) {
        return;
    }
    free(menu->items);
    free(menu);
}

size_t menu_count(const menu_t *const menu)
{
    return menu->count;
}

const menu_item_t *menu_at(const menu_t *const menu, const size_t index)
{
    return index < menu->count ? &menu->items[index] : NULL;
}

static int compare_item_with_name(const void *const key, const void *const element)
{
    const menu_item_t *const item = element;

    return strcmp(key, item->name);
}

long menu_find(const menu_t *const menu, const char *const name)
{
    if (menu->count == 0) {
        return -1;
    }
    const menu_item_t *const found = bsearch(name, menu->items, menu->count,
                                             sizeof menu->items[0],
                                             compare_item_with_name);

    return found == NULL ? -1 : (long)(found - menu->items);
}

/* Doubles the room for entries. The old block stays valid on failure. */
static bool entries_make_room(entry_t **const entries, size_t *const capacity,
                              const size_t count)
{
    if (count < *capacity) {
        return true;
    }
    const size_t new_capacity = *capacity == 0 ? FIRST_CAPACITY : *capacity * 2;
    entry_t *const bigger = realloc(*entries, new_capacity * sizeof *bigger);

    if (bigger == NULL) {
        return false;
    }
    *entries = bigger;
    *capacity = new_capacity;
    return true;
}

static int compare_entries(const void *const left, const void *const right)
{
    const entry_t *const a = left;
    const entry_t *const b = right;
    const int by_name = strcmp(a->item.name, b->item.name);

    if (by_name != 0) {
        return by_name;
    }
    return a->line < b->line ? -1 : (a->line > b->line ? 1 : 0);
}

/* A menu line looks like:  iced latte 500   (name, a space, price in cents) */
static bool menu_parse_line(const char *const line, menu_item_t *const item)
{
    const char *const last_space = strrchr(line, ' ');
    if (last_space == NULL) {
        return false;
    }

    const size_t name_length = (size_t)(last_space - line);
    if (name_length == 0 || name_length >= ITEM_NAME_SIZE) {
        return false;
    }

    long price = 0;
    if (!text_parse_long(last_space + 1, PRICE_MIN_CENTS, PRICE_MAX_CENTS,
                         &price)) {
        return false;
    }

    memcpy(item->name, line, name_length);
    item->name[name_length] = '\0';
    item->price_cents = (int)price;
    return true;
}

menu_status_t menu_load(const char *const path, menu_t **const out_menu,
                        size_t *const error_line)
{
    menu_status_t status = MENU_OK;
    menu_t *menu = NULL;
    entry_t *entries = NULL;
    size_t entry_count = 0;
    size_t entry_capacity = 0;
    FILE *const file = fopen(path, "r");
    if (file == NULL) {
        return MENU_ERR_OPEN;
    }

    menu = menu_create();
    if (menu == NULL) {
        status = MENU_ERR_MEMORY;
        goto cleanup;
    }

    char line[LINE_SIZE];
    size_t line_number = 0;
    line_status_t read_status = text_read_line(file, sizeof line, line);

    while (read_status != LINE_EOF) {
        line_number++;
        entry_t entry = {.line = line_number};

        if (read_status == LINE_TOO_LONG) {
            status = MENU_ERR_FORMAT;
        } else if (!text_is_skippable(line)) {
            if (!menu_parse_line(line, &entry.item)) {
                status = MENU_ERR_FORMAT;
            } else if (!entries_make_room(&entries, &entry_capacity,
                                          entry_count)) {
                status = MENU_ERR_MEMORY;
            } else {
                entries[entry_count++] = entry;
            }
        }

        if (status != MENU_OK) {
            *error_line = line_number;
            goto cleanup;
        }
        read_status = text_read_line(file, sizeof line, line);
    }

    if (entry_count == 0) {
        status = MENU_ERR_EMPTY;
        goto cleanup;
    }

    /* One sort, then duplicates are neighbours. The earliest line that
       repeats an earlier name is the one we report, as the array version did. */
    qsort(entries, entry_count, sizeof *entries, compare_entries);
    size_t first_duplicate_line = 0;
    for (size_t i = 1; i < entry_count; i++) {
        if (strcmp(entries[i - 1].item.name, entries[i].item.name) == 0 &&
            (first_duplicate_line == 0 ||
             entries[i].line < first_duplicate_line)) {
            first_duplicate_line = entries[i].line;
        }
    }
    if (first_duplicate_line != 0) {
        *error_line = first_duplicate_line;
        status = MENU_ERR_FORMAT;
        goto cleanup;
    }

    menu->items = malloc(entry_count * sizeof *menu->items);
    if (menu->items == NULL) {
        status = MENU_ERR_MEMORY;
        goto cleanup;
    }
    for (size_t i = 0; i < entry_count; i++) {
        menu->items[i] = entries[i].item;
    }
    menu->count = entry_count;
    menu->capacity = entry_count;

cleanup:
    free(entries);
    fclose(file);
    if (status != MENU_OK) {
        menu_destroy(menu);
        return status;
    }
    *out_menu = menu;
    return MENU_OK;
}

const char *menu_status_text(const menu_status_t status)
{
    static const char *const texts[] = {
        [MENU_OK] = "ok",
        [MENU_ERR_OPEN] = "cannot open the menu file",
        [MENU_ERR_FORMAT] = "bad line in the menu file",
        [MENU_ERR_EMPTY] = "the menu file has no items",
        [MENU_ERR_MEMORY] = "out of memory",
    };
    return texts[status];
}
