#include <stdio.h>

#define MENU_LIST(X)              \
    X(MENU_ESPRESSO, "espresso", 120) \
    X(MENU_LATTE, "latte", 180)       \
    X(MENU_MOCHA, "mocha", 200)

#define AS_ENUM(id, name, price) id,
enum menu_item { MENU_LIST(AS_ENUM) MENU_COUNT };
#undef AS_ENUM

#define AS_NAME(id, name, price) [id] = name,
static const char *const menu_names[MENU_COUNT] = { MENU_LIST(AS_NAME) };
#undef AS_NAME

#define AS_PRICE(id, name, price) [id] = price,
static const int menu_prices[MENU_COUNT] = { MENU_LIST(AS_PRICE) };
#undef AS_PRICE

int main(void)
{
    for (int item = 0; item < MENU_COUNT; item++) {
        printf("%d  %-9s %d cents\n", item, menu_names[item],
               menu_prices[item]);
    }
    return 0;
}
