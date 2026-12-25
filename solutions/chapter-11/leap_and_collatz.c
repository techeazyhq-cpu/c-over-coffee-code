#include <stdbool.h>
#include <stdio.h>

#define FIRST_YEAR 1900
#define LAST_YEAR 2100

static bool is_leap_year(const int year)
{
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

static int collatz_steps(const long start)
{
    long number = start;
    int steps = 0;

    while (number != 1) {
        number = (number % 2 == 0) ? number / 2 : 3 * number + 1;
        steps++;
    }
    return steps;
}

int main(void)
{
    int count = 0;

    for (int year = FIRST_YEAR; year <= LAST_YEAR; year++) {
        if (is_leap_year(year)) {
            count++;
        }
    }
    printf("%d leap years from %d to %d\n", count, FIRST_YEAR, LAST_YEAR);
    printf("is_leap_year: 1900 %d, 2000 %d, 2100 %d\n", is_leap_year(1900),
           is_leap_year(2000), is_leap_year(2100));
    printf("Collatz(27) takes %d steps\n", collatz_steps(27));
    return 0;
}
