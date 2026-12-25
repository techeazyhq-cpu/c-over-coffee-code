#include <stdbool.h>
#include <stdio.h>

#define DAY_COUNT 7

struct drink {
    const char *name;
    bool is_hot;
    int         price_cents;
    int         shots;
    double      milk_litres;
};

static void show_drink(const struct drink drink)
{
    printf("%-10s %4d cents, %d shot(s), %.2f L milk\n",
           drink.name, drink.price_cents, drink.shots, drink.milk_litres);
}

int main(void)
{
    /* Positional: you must remember the order of every field. */
    const struct drink old_way = {"latte", 350, 1, 0.25};

    /* Designated: each value names its field, any order, and
       fields you leave out become zero. */
    const struct drink espresso = {.name = "espresso", .price_cents = 250};
    const struct drink mocha = {
        .milk_litres = 0.20, .name = "mocha", .shots = 2, .price_cents = 420
    };

    show_drink(old_way);
    show_drink(espresso);
    show_drink(mocha);

    /* Designated array initializers: busy days are named by index. */
    const int cups_per_day[DAY_COUNT] = {[5] = 90, [6] = 75, [0] = 40};
    for (int day = 0; day < DAY_COUNT; day++) {
        printf("day %d: %d cups\n", day, cups_per_day[day]);
    }

    /* A compound literal is a nameless struct made on the spot. */
    show_drink((struct drink){.name = "tea", .price_cents = 180});
    return 0;
}
