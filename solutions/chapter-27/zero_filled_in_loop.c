#include <stdio.h>

#define SEAT_COUNT 1000000

static int seats[SEAT_COUNT] = {1};      /* data: stored in the file (4 MB) */

int main(void)
{
    for (size_t i = 1; i < SEAT_COUNT; i++) {
        seats[i] = 0;
    }
    printf("first %d, last %d\n", seats[0], seats[SEAT_COUNT - 1]);
    return 0;
}
