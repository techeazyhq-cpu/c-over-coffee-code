#include <stddef.h>
#include <stdio.h>

#define MENU_SIZE 4
#define DISCOUNT 10

/* The caller owns both rows. We fill result from prices. */
void make_discounted(const int *const prices,
                     int *const result,
                     const size_t count)
{
    for (size_t i = 0; i < count; i++) {
        result[i] = prices[i] - DISCOUNT;
    }
}

int main(void)
{
    const int prices[MENU_SIZE] = {120, 150, 180, 200};
    int cheaper[MENU_SIZE];

    make_discounted(prices, cheaper, MENU_SIZE);

    for (size_t i = 0; i < MENU_SIZE; i++) {
        printf("%d -> %d\n", prices[i], cheaper[i]);
    }
    return 0;
}
