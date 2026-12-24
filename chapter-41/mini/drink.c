#include <string.h>

#include "drink.h"

#define PRICE_COFFEE 250
#define PRICE_TEA 180

int drink_price(const char name[])
{
    if (strcmp(name, "coffee") == 0) {
        return PRICE_COFFEE;
    }
    if (strcmp(name, "tea") == 0) {
        return PRICE_TEA;
    }
    return -1;
}
