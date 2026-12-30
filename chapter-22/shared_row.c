#include <stddef.h>
#include <stdio.h>

#define MENU_SIZE 4
#define DISCOUNT 10

void print_prices(const char label[],
                  const int *const prices,
                  const size_t count)
{
    printf("%-7s:", label);
    for (size_t i = 0; i < count; i++) {
        printf(" %d", prices[i]);
    }
    printf("\n");
}

void apply_discount(int *const prices, const size_t count)
{
    for (size_t i = 0; i < count; i++) {
        prices[i] -= DISCOUNT;
    }
}

int main(void)
{
    int prices[MENU_SIZE] = {120, 150, 180, 200};

    print_prices("before", prices, MENU_SIZE);
    apply_discount(prices, MENU_SIZE);
    print_prices("after", prices, MENU_SIZE);
    return 0;
}
