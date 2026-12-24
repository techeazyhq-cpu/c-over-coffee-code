#include <stdio.h>

void print_order(int *order_slip)
{
    if (order_slip == NULL) {
        printf("No order to show.\n");
        return;
    }
    printf("Order: %d cups\n", *order_slip);
}

int main(void)
{
    int *order_slip = NULL;

    print_order(order_slip);

    {
        int cups = 3;

        order_slip = &cups;
        print_order(order_slip);
        order_slip = NULL;
    }

    print_order(order_slip);
    return 0;
}
