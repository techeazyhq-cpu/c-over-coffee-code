#include <stdio.h>

int main(void)
{
    const int cups_ordered = 0;

    if (cups_ordered == 3) {
        printf("The order has 3 cups\n");
    }
    printf("cups_ordered is still %d\n", cups_ordered);
    return 0;
}
