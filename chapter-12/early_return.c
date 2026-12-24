#include <stdio.h>

void print_receipt(const int cups, const double price_per_cup)
{
    if (cups <= 0) {
        printf("Nothing to print\n");
        return;
    }
    printf("%d cups x %.2f = %.2f\n", cups, price_per_cup, cups * price_per_cup);
}

int main(void)
{
    print_receipt(3, 4.50);
    print_receipt(0, 4.50);
    return 0;
}
