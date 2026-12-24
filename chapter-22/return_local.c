#include <stddef.h>

#define MENU_SIZE 4
#define DISCOUNT 10

int *make_discounted_row(const int *const prices, const size_t count)
{
    int result[MENU_SIZE];

    for (size_t i = 0; i < count; i++) {
        result[i] = prices[i] - DISCOUNT;
    }
    return result;
}

int main(void)
{
    const int prices[MENU_SIZE] = {120, 150, 180, 200};

    const int *const cheaper = make_discounted_row(prices, MENU_SIZE);
    return cheaper == NULL;
}
