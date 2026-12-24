#include <stdio.h>

static void check_order(const int cups)
{
    printf("Order of %d cups\n", cups);
    if (cups > 5) {
        printf("  Big order\n");
        printf("  Call the manager\n");
    }
}

int main(void)
{
    check_order(2);
    check_order(8);
    return 0;
}
