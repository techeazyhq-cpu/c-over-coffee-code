#include <stdio.h>

#define PAISE_PER_RUPEE 100
#define NO_MORE_ITEMS 0.0

int main(void)
{
    double price = 0.0;
    long total_paise = 0;
    int item_count = 0;

    printf("Price of the item in rupees (0 to finish): ");
    while (scanf("%lf", &price) == 1 && price != NO_MORE_ITEMS) {
        if (price < 0.0) {
            printf("A price cannot be negative.\n");
        } else {
            /* Round to whole paise and add integers: no float drift. */
            total_paise += (long)(price * PAISE_PER_RUPEE + 0.5);
            item_count++;
        }
        printf("Price of the item in rupees (0 to finish): ");
    }
    printf("\n%d items, total %ld.%02ld rupees\n", item_count,
           total_paise / PAISE_PER_RUPEE, total_paise % PAISE_PER_RUPEE);
    return 0;
}
