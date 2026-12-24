#include <stdio.h>

#define ORDER_COUNT 6

static int g_cups_sold;

static void sell_cups(const int cups)
{
    g_cups_sold += cups;
}

static void close_till(int *const counter)
{
    *counter = 0; /* meant for a different counter */
}

int main(void)
{
    const int orders[ORDER_COUNT] = {2, 1, 3, 1, 4, 2};

    for (int index = 0; index < ORDER_COUNT; index++) {
        sell_cups(orders[index]);
        if (index == 3) {
            close_till(&g_cups_sold);
        }
    }
    printf("cups sold today: %d (expected 13)\n", g_cups_sold);
    return 0;
}
