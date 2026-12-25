/* Exercise 33: menu_x.c with a fourth column, is_hot. Only hot drinks print. */
#include <stdio.h>

#define MENU_LIST(X)                          \
    X(MENU_ESPRESSO, "espresso", 120, 1)      \
    X(MENU_LATTE, "latte", 180, 1)            \
    X(MENU_COLD_BREW, "cold brew", 220, 0)    \
    X(MENU_MOCHA, "mocha", 200, 1)            \
    X(MENU_ICED_TEA, "iced tea", 90, 0)

#define AS_ENUM(id, name, price, is_hot) id,
enum menu_item { MENU_LIST(AS_ENUM) MENU_COUNT };
#undef AS_ENUM

#define AS_NAME(id, name, price, is_hot) [id] = name,
static const char *const menu_names[MENU_COUNT] = { MENU_LIST(AS_NAME) };
#undef AS_NAME

#define AS_PRICE(id, name, price, is_hot) [id] = price,
static const int menu_prices[MENU_COUNT] = { MENU_LIST(AS_PRICE) };
#undef AS_PRICE

#define AS_HOT(id, name, price, is_hot) [id] = is_hot,
static const int menu_is_hot[MENU_COUNT] = { MENU_LIST(AS_HOT) };
#undef AS_HOT

int main(void)
{
    printf("hot drinks:\n");
    for (int item = 0; item < MENU_COUNT; item++) {
        if (menu_is_hot[item]) {
            printf("%d  %-9s %d cents\n", item, menu_names[item], menu_prices[item]);
        }
    }
    return 0;
}
