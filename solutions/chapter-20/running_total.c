#include <stdio.h>

#define DAYS_IN_WEEK 7

int main(void)
{
    const int sales[DAYS_IN_WEEK] = {120, 95, 140, 110, 180, 250, 210};
    int running_total = 0;

    for (int day = 0; day < DAYS_IN_WEEK; day++) {
        running_total += sales[day];
        printf("day %d: sales %3d, total so far %4d\n",
               day + 1, sales[day], running_total);
    }
    return 0;
}
