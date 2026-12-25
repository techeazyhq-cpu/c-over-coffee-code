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

    int days = 0;
    for (int i = 0; i < month; i++) {
        days += days_in_month[i];
    }
    printf("%d days from 1 January to the end of month %d.\n", days, month);
    return 0;
}
