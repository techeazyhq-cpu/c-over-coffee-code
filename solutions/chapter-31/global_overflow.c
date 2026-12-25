#include <stdio.h>

#define SEAT_COUNT 4

static int g_seats[SEAT_COUNT] = {1, 2, 3, 4};
static int g_next_to_it = 99;

int main(void)
{
    for (int index = 0; index <= SEAT_COUNT; index++) { /* <= is the bug */
        g_seats[index] = 0;
    }
    printf("seat 0 = %d, neighbour = %d\n", g_seats[0], g_next_to_it);
    return 0;
}
