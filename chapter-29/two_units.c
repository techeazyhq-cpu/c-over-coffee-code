#include <stdio.h>
#include <stdlib.h>

#define PRICE_COUNT 4
#define NAME_BYTES 32

/* Rents both units or neither. Returns 1 on success, 0 on failure. */
static int rent_two_units(int **const prices, char **const name)
{
    int *const new_prices = malloc(PRICE_COUNT * sizeof *new_prices);

    if (new_prices == NULL) {
        return 0;
    }

    char *const new_name = malloc(NAME_BYTES);

    if (new_name == NULL) {
        free(new_prices);
        return 0;
    }

    *prices = new_prices;
    *name = new_name;
    return 1;
}

int main(void)
{
    int *prices = NULL;
    char *name = NULL;

    if (!rent_two_units(&prices, &name)) {
        fprintf(stderr, "Could not rent the units.\n");
        return 1;
    }

    snprintf(name, NAME_BYTES, "Table by the window");
    for (int index = 0; index < PRICE_COUNT; index++) {
        prices[index] = 80 + index;
    }
    printf("%s: %d %d %d %d\n", name, prices[0], prices[1], prices[2],
           prices[3]);

    free(prices);
    free(name);
    return 0;
}
