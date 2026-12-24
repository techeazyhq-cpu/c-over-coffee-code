#include <stdio.h>

#define START_YEAR 1980
#define MAX_ROUNDS 10000
#define STUCK (-1)

static int is_leap_year(const int year)
{
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

/* Turns "days since 1 January 1980" into a year. This is the buggy version. */
static int year_from_days_buggy(const int days_since_start)
{
    int days = days_since_start;
    int year = START_YEAR;
    int rounds = 0;

    while (days > 365 && rounds < MAX_ROUNDS) {
        if (is_leap_year(year)) {
            if (days > 366) {
                days -= 366;
                year++;
            }
        } else {
            days -= 365;
            year++;
        }
        rounds++;
    }
    return rounds == MAX_ROUNDS ? STUCK : year;
}

static int year_from_days_fixed(const int days_since_start)
{
    int days = days_since_start;
    int year = START_YEAR;

    while (days > 365) {
        const int year_length = is_leap_year(year) ? 366 : 365;

        if (days <= year_length) {
            break;
        }
        days -= year_length;
        year++;
    }
    return year;
}

static void show(const char label[], const int days_since_start)
{
    const int buggy = year_from_days_buggy(days_since_start);

    printf("%-12s buggy: ", label);
    if (buggy == STUCK) {
        printf("stuck in the loop!   ");
    } else {
        printf("year %d              ", buggy);
    }
    printf("fixed: year %d\n", year_from_days_fixed(days_since_start));
}

int main(void)
{
    const int days_before_2008 = 28 * 365 + 7;

    show("30 Dec 2008", days_before_2008 + 365);
    show("31 Dec 2008", days_before_2008 + 366);
    show("1 Jan 2009", days_before_2008 + 367);
    return 0;
}
