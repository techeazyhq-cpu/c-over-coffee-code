#include <stdio.h>

#define NO_MORE_ORDERS 0

int main(void)
{
    int cups = 0;
    int total_cups = 0;
    int order_count = 0;

    printf("Cups per order (0 to finish): ");
    while (scanf("%d", &cups) == 1 && cups != NO_MORE_ORDERS) {
        total_cups += cups;
        order_count++;
        printf("Cups per order (0 to finish): ");
    }
    printf("%d orders, %d cups in total\n", order_count, total_cups);
    return 0;
}
