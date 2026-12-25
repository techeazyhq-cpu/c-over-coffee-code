#include <stdbool.h>
#include <stdio.h>

#define FEBRUARY 2
#define LEAP_FEBRUARY_DAYS 29
#define SHORT_FEBRUARY_DAYS 28

static int days_in_month(const int month, const bool is_leap_year)
{
    switch (month) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
    case 10:
    case 12:
        return 31;
    case 4:
    case 6:
    case 9:
    case 11:
        return 30;
    case FEBRUARY:
        return is_leap_year ? LEAP_FEBRUARY_DAYS : SHORT_FEBRUARY_DAYS;
    default:
        return 0;   /* not a month */
    }
}

int main(void)
{
    int total = 0;

    for (int month = 1; month <= 12; month++) {
        total += days_in_month(month, false);
    }
    printf("normal year: %d days, leap year February: %d days\n", total,
           days_in_month(FEBRUARY, true));
    return 0;
}
