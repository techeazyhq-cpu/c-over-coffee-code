#ifndef MENU_H
#define MENU_H

#include <stddef.h>

#define ITEM_NAME_SIZE 32
#define ITEM_CODE_SIZE 9              /* up to 8 letters, and the stop byte */
#define PRICE_MIN_CENTS 1
#define PRICE_MAX_CENTS 100000

typedef struct {
    char name[ITEM_NAME_SIZE];
    char code[ITEM_CODE_SIZE];        /* short code such as "LAT"; may be "" */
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

/* A menu line is   name price   or   [CODE] name price.
   On success the caller owns *out_menu and must call menu_destroy().
   On a format error, *error_line says which line was wrong. */
menu_status_t menu_load(const char *const path, menu_t **const out_menu,
                        size_t *const error_line);
void menu_destroy(menu_t *const menu);

size_t menu_count(const menu_t *const menu);
const menu_item_t *menu_at(const menu_t *const menu, const size_t index);
/* Finds an item by its full name OR by its short code.
   Returns the position of the item, or -1 if it is not on the menu. */
long menu_find(const menu_t *const menu, const char *const name);
/* The number of letters in the longest item name (0 for an empty menu). */
size_t menu_name_longest(const menu_t *const menu);

const char *menu_status_text(const menu_status_t status);

#endif
