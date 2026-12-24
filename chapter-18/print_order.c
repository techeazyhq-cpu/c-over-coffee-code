#include <stdio.h>

void print_order(const int *const order_slip)
{
    if (order_slip == NULL) {
        printf("No order to show.\n");
        return;
    }
    printf("Order: %d cups\n", *order_slip);
}

int main(void)
{
    const int cups = 3;

    print_order(&cups);
    print_order(NULL);
    return 0;
}
