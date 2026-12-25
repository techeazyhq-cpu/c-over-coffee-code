#include <stdio.h>

#define DAY_COUNT 4

int main(void)
{
    const int cups[DAY_COUNT] = {10, 11, 12, 10};
    int total = 0;

    for (int day = 0; day < DAY_COUNT; day++) {
        total += cups[day];
    }
    const double average = total / DAY_COUNT;      /* BUG: integer division */

    printf("average %.2f cups a day (expected 10.75)\n", average);
    return 0;
}
