/* Exercise 32: designated array initializers with an enum index.
   Build: gcc -std=c11 -Wall -Wextra -Wpedantic */
#include <assert.h>
#include <stdio.h>

enum weekday {
    MONDAY, TUESDAY, WEDNESDAY, THURSDAY, FRIDAY, SATURDAY, SUNDAY,
    WEEKDAY_COUNT                           /* always last: the count */
};

static const char *const day_names[] = {
    [SUNDAY] = "Sun", [MONDAY] = "Mon", [TUESDAY] = "Tue",
    [WEDNESDAY] = "Wed", [THURSDAY] = "Thu", [FRIDAY] = "Fri",
    [SATURDAY] = "Sat",
};

static_assert(sizeof day_names / sizeof day_names[0] == WEEKDAY_COUNT,
              "day_names needs one entry for every weekday");

int main(void)
{
    for (int day = MONDAY; day < WEEKDAY_COUNT; day++) {
        printf("%d: %s\n", day, day_names[day]);
    }
    return 0;
}
