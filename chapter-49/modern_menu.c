/* modern_menu.c: the same menu, written in the C23 style. */
#include <stdio.h>

enum temperature : unsigned char { COLD, HOT };

struct item {
    const char       *name;
    int               price_cents;
    enum temperature  temperature;
    int               in_stock;
};

constexpr int MENU_SIZE = 4;

[[nodiscard]] static const struct item *
find_cheapest_hot(const struct item menu[], const int count)
{
    const struct item *best = nullptr;

    for (int i = 0; i < count; i++) {
        const bool available = menu[i].in_stock > 0;

        if (menu[i].temperature == HOT && available) {
            if (best == nullptr || menu[i].price_cents < best->price_cents) {
                best = &menu[i];
            }
        }
    }
    return best;
}

int main(void)
{
    static const struct item menu[MENU_SIZE] = {
        {.name = "espresso", .price_cents = 250,
         .temperature = HOT, .in_stock = 20},
        {.name = "iced tea", .price_cents = 200,
         .temperature = COLD},                       /* in_stock is 0 */
        {.name = "latte", .price_cents = 350,
         .temperature = HOT, .in_stock = 12},
        {.name = "cold brew", .price_cents = 380,
         .temperature = COLD, .in_stock = 8},
    };
    long stock_value = 0;

    for (int i = 0; i < MENU_SIZE; i++) {
        const bool is_hot = menu[i].temperature == HOT;

        printf("%-10s %4d cents  %s  stock %d\n", menu[i].name,
               menu[i].price_cents, is_hot ? "hot " : "cold",
               menu[i].in_stock);
        stock_value += (long)menu[i].price_cents * menu[i].in_stock;
    }

    const struct item *cheapest = find_cheapest_hot(menu, MENU_SIZE);

    if (cheapest != nullptr) {
        printf("Cheapest hot drink in stock: %s\n", cheapest->name);
    }
    printf("Value of stock: %ld cents\n", stock_value);
    return 0;
}
