#include <stdio.h>

#define SEAT_COUNT 1000000

static int seats[SEAT_COUNT];            /* bss: zero at the start, tiny file */

int main(void)
{
    printf("first %d, last %d\n", seats[0], seats[SEAT_COUNT - 1]);
    return 0;
}
