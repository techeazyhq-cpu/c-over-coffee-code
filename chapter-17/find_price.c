#include <stdio.h>

#define ESPRESSO 1
#define LATTE 2
#define MOCHA 3

static int espresso_price = 90;
static int latte_price = 120;

/* Returns a slip to the price, or NULL if the drink is not on the menu. */
int *find_price(const int drink_code)
{
    if (drink_code == ESPRESSO) {
        return &espresso_price;
    }
    if (drink_code == LATTE) {
        return &latte_price;
    }
    return NULL;
}

void print_price(const int drink_code)
{
    int *price_slip = find_price(drink_code);

    if (price_slip == NULL) {
        printf("Drink %d is not on the menu.\n", drink_code);
        return;
    }
    printf("Drink %d costs %d.\n", drink_code, *price_slip);
}

int main(void)
{
    print_price(ESPRESSO);
    print_price(LATTE);
    print_price(MOCHA);
    return 0;
}
