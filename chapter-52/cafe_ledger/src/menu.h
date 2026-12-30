#ifndef MENU_H
#define MENU_H

#include <stddef.h>

#define ITEM_NAME_SIZE 32
#define PRICE_MIN_CENTS 1
#define PRICE_MAX_CENTS 100000

typedef struct {
    char name[ITEM_NAME_SIZE];
    int price_cents;
} menu_item_t;

/* Opaque: only menu.c knows what is inside. */
typedef struct menu menu_t;

typedef enum {
    MENU_OK,
    MENU_ERR_OPEN,
    MENU_ERR_FORMAT,
    MENU_ERR_EMPTY,
    MENU_ERR_MEMORY
} menu_status_t;

/* On success the caller owns *out_menu and must call menu_destroy().
   On a format error, *error_line says which line could not be used. */
menu_status_t menu_load(const char *const path, menu_t **const out_menu,
                        size_t *const error_line);
void menu_destroy(menu_t *const menu);

size_t menu_count(const menu_t *const menu);
const menu_item_t *menu_at(const menu_t *const menu, const size_t index);
/* Returns the position of the item, or -1 if the name is not on the menu. */
long menu_find(const menu_t *const menu, const char *const name);

const char *menu_status_text(const menu_status_t status);

#endif
