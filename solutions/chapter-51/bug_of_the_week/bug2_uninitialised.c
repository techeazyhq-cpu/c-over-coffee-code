#include <stdio.h>

#define SALE_COUNT 3

/* Leaves old values on the stack, as any earlier function call would. */
static void earlier_work(void)
{
    int scratch[16];

    for (int i = 0; i < 16; i++) {
        scratch[i] = 999;
    }
    printf("scratch ends with %d\n", scratch[15]);
}

static int sum_sales(const int sales[], const int count)
{
    int total;                                     /* BUG: never set */

    for (int i = 0; i < count; i++) {
        total += sales[i];
    }
    return total;
}

int main(void)
{
    const int sales[SALE_COUNT] = {100, 250, 75};

    earlier_work();

    printf("sales total: %d (expected 425)\n", sum_sales(sales, SALE_COUNT));
    return 0;
}
