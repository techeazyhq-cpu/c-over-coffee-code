#ifndef MENU_H
#define MENU_H

#include <stdbool.h>
#include <stddef.h>

size_t menu_size(void);
const char *menu_name(const size_t index);
int menu_price_cents(const size_t index);

/* Looks for name on the menu. Returns true and sets *index if found. */
bool menu_find(const char name[], size_t *const index);

#endif
