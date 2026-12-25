#include <stdio.h>

#define ESPRESSO 1
#define LATTE 2
#define MOCHA 3
#define FOUND 0
#define NOT_FOUND (-1)

static int espresso_price = 90;
static int latte_price = 120;

/* Returns a slip to the price, or NULL if the drink is not on the menu. */
static int *find_price(const int drink_code)
{
    if (drink_code == ESPRESSO) {
        return &espresso_price;
    }
    if (drink_code == LATTE) {
        return &latte_price;
    }
    return NULL;
}

/* a safe price. 0 means "not on the menu". */
static int price_or_zero(const int drink_code)
{
    const int *price_slip = find_price(drink_code);

    return price_slip == NULL ? 0 : *price_slip;
}

/* the out-parameter design. The answer and the "did it work"
   are separate, so a price of 0 is never confused with "not found". */
static int get_price(const int drink_code, int *price_out)
{
    if (price_out == NULL) {
        return NOT_FOUND;
    }
    const int *price_slip = find_price(drink_code);

    if (price_slip == NULL) {
        return NOT_FOUND;
    }
    *price_out = *price_slip;
    return FOUND;
}

/* blank the slip before the house goes away. */
static void blank_before_the_block_ends(void)
{
    int *cups_slip = NULL;

    {
        int cups = 3;

        cups_slip = &cups;
        printf("inside the block: %d\n", *cups_slip);
        cups_slip = NULL;     /* the house is about to be demolished */
    }
    if (cups_slip != NULL) {
        printf("after the block: %d\n", *cups_slip);
    } else {
        printf("after the block: the slip is blank, so we do not follow it\n");
    }
}

int main(void)
{
    printf("prices: %d %d %d\n", price_or_zero(ESPRESSO), price_or_zero(LATTE),
           price_or_zero(MOCHA));

    int price = 0;
    const int result = get_price(LATTE, &price);
    printf("get_price(LATTE): %d, price %d\n", result, price);
    printf("get_price(MOCHA): %d\n", get_price(MOCHA, &price));
    printf("get_price(LATTE, NULL): %d\n", get_price(LATTE, NULL));

    blank_before_the_block_ends();
    return 0;
}
