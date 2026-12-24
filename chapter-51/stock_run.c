#include <stdio.h>

#define DAY_COUNT 30
#define START_STOCK 400

static int cups_sold_on(const int day)
{
    return 10 + (day * 7) % 11;
}

int main(void)
{
    int stock = START_STOCK;

    for (int day = 1; day <= DAY_COUNT; day++) {
        const int sold = cups_sold_on(day);

        stock -= sold;
    }
    printf("final stock: %d\n", stock);
    return 0;
}
