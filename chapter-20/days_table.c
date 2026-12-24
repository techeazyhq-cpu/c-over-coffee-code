#include <stdio.h>

#define MONTHS_IN_YEAR 12

int main(void)
{
    const int days_in_month[MONTHS_IN_YEAR] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };
    int month = 0;

    printf("Month number (1 to 12): ");
    const int items_read = scanf("%d", &month);

    if (items_read != 1 || month < 1 || month > MONTHS_IN_YEAR) {
        printf("That is not a month number.\n");
        return 1;
    }

    printf("Month %d has %d days.\n", month, days_in_month[month - 1]);
    return 0;
}
