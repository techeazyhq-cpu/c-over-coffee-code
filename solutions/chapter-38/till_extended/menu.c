#include "menu.h"

#include <string.h>

struct menu_item {
    const char *name;
    int price_cents;
};

static const struct menu_item items[] = {
    {"espresso", 250},
    {"latte", 400},
    {"tea", 300},
    {"muffin", 350},
};

#define ITEM_COUNT (sizeof items / sizeof items[0])

size_t menu_size(void)
{
    return ITEM_COUNT;
}

const char *menu_name(const size_t index)
{
    return items[index].name;
}

int menu_price_cents(const size_t index)
{
    return items[index].price_cents;
}

bool menu_find(const char name[], size_t *const index)
{
    for (size_t i = 0; i < ITEM_COUNT; i++) {
        if (strcmp(items[i].name, name) == 0) {
            *index = i;
            return true;
        }
    }
    return false;
}
