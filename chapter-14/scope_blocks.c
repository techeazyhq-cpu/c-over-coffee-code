#include <stdio.h>

int main(void)
{
    const int cups_ordered = 2;

    if (cups_ordered > 1) {
        const int discount_percent = 10;
        printf("Discount: %d%%\n", discount_percent);
    }

    printf("Cups: %d\n", cups_ordered);
    printf("Discount: %d%%\n", discount_percent);
    return 0;
}
