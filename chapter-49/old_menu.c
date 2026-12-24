/* old_menu.c: the café menu, written in the C89 style. */
#include <stdio.h>

#define MENU_SIZE 4
#define HOT 1
#define COLD 0

struct item {
    const char *name;
    int         price_cents;
    int         is_hot;
    int         in_stock;
};

static const struct item *find_cheapest_hot(const struct item menu[],
                                            const int count)
{
    const struct item *best;
    int i;

    best = NULL;
    for (i = 0; i < count; i++) {
        if (menu[i].is_hot && menu[i].in_stock > 0) {
            if (best == NULL || menu[i].price_cents < best->price_cents) {
                best = &menu[i];
            }
        }
    }
    return best;
}

int main(void)
{
    static const struct item menu[MENU_SIZE] = {
        {"espresso", 250, HOT, 20},
        {"iced tea", 200, COLD, 0},
        {"latte", 350, HOT, 12},
        {"cold brew", 380, COLD, 8}
    };
    const struct item *cheapest;
    long stock_value;
    int i;

    stock_value = 0;
    for (i = 0; i < MENU_SIZE; i++) {
        printf("%-10s %4d cents  %s  stock %d\n", menu[i].name,
               menu[i].price_cents, menu[i].is_hot ? "hot " : "cold",
               menu[i].in_stock);
        stock_value += (long)menu[i].price_cents * menu[i].in_stock;
    }

    cheapest = find_cheapest_hot(menu, MENU_SIZE);
    if (cheapest != NULL) {
        printf("Cheapest hot drink in stock: %s\n", cheapest->name);
    }
    printf("Value of stock: %ld cents\n", stock_value);
    return 0;
}
