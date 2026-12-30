#include "menu.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "text.h"

#define LINE_SIZE 128
#define FIRST_CAPACITY 4

struct menu {
    menu_item_t *items;
    size_t count;
    size_t capacity;
};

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

long menu_find(const menu_t *const menu, const char *const name)
{
    for (size_t i = 0; i < menu->count; i++) {
        if (strcmp(menu->items[i].name, name) == 0) {
            return (long)i;
        }
    }
    return -1;
}

static bool menu_make_room(menu_t *const menu)
{
    if (menu->count < menu->capacity) {
        return true;
    }
    const size_t new_capacity =
        menu->capacity == 0 ? FIRST_CAPACITY : menu->capacity * 2;
    menu_item_t *const bigger =
        realloc(menu->items, new_capacity * sizeof *bigger);
    if (bigger == NULL) {
        return false; /* the old block is still ours and still valid */
    }
    menu->items = bigger;
    menu->capacity = new_capacity;
    return true;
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
        menu_item_t item = {0};

        if (read_status == LINE_TOO_LONG) {
            status = MENU_ERR_FORMAT;
        } else if (!text_is_skippable(line)) {
            if (!menu_parse_line(line, &item) ||
                menu_find(menu, item.name) >= 0) {
                status = MENU_ERR_FORMAT;
            } else if (!menu_make_room(menu)) {
                status = MENU_ERR_MEMORY;
            } else {
                menu->items[menu->count++] = item;
            }
        }

        if (status != MENU_OK) {
            *error_line = line_number;
            goto cleanup;
        }
        read_status = text_read_line(file, sizeof line, line);
    }

    if (menu->count == 0) {
        status = MENU_ERR_EMPTY;
    }

cleanup:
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
        [MENU_ERR_FORMAT] = "unusable line in the menu file",
        [MENU_ERR_EMPTY] = "the menu file has no items",
        [MENU_ERR_MEMORY] = "out of memory",
    };
    return texts[status];
}
