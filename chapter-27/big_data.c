#include <stdio.h>

#define SEAT_COUNT 1000000

static int seats[SEAT_COUNT] = {1};

int main(void)
{
    printf("seats[0] = %d, seats[%d] = %d\n",
           seats[0], SEAT_COUNT - 1, seats[SEAT_COUNT - 1]);
    return 0;
}
