#include <stdio.h>

#define SEAT_COUNT 4

int main(void)
{
    int seats[SEAT_COUNT] = {1, 2, 3, 4};
    int guard = 99;

    for (int index = 0; index <= SEAT_COUNT; index++) { /* <= is the bug */
        seats[index] = 0;
    }
    printf("first seat = %d, guard = %d\n", seats[0], guard);
    return 0;
}
