#include <stdio.h>
#include <stdlib.h>

#define DRINK_COUNT 4
#define ORDER_COUNT 8

static const char *const g_drink_names[DRINK_COUNT] = {
    "espresso", "latte", "mocha", "tea"
};

static int *make_tally(void)
{
    int *const tally = malloc(DRINK_COUNT * sizeof *tally);

    if (tally == NULL) {
        return NULL;
    }
    tally[0] = 0; /* the other three start with whatever was there */
    return tally;
}

static void count_orders(int *const tally, const int orders[],
                         const int order_count)
{
    for (int index = 0; index < order_count; index++) {
        tally[orders[index]]++;
    }
}

static void print_tally(const int tally[])
{
    for (int drink = 0; drink <= DRINK_COUNT; drink++) {
        printf("%-9s %d\n", g_drink_names[drink], tally[drink]);
    }
}

int main(void)
{
    const int orders[ORDER_COUNT] = {0, 1, 1, 2, 3, 1, 0, 2};
    int *const tally = make_tally();

    if (tally == NULL) {
        return 1;
    }
    count_orders(tally, orders, ORDER_COUNT);
    print_tally(tally);
    return 0;
}
