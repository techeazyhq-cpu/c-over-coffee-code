#include <stdio.h>

#define DAY_COUNT 5

static int week_total(const int cups[], const int count)
{
    int total = 0;

    for (int day = 0; day <= count; day++) {       /* BUG: <= */
        total += cups[day];
    }
    return total;
}

int main(void)
{
    const int cups[DAY_COUNT] = {12, 7, 9, 15, 11};

    printf("total cups: %d (expected 54)\n", week_total(cups, DAY_COUNT));
    return 0;
}
