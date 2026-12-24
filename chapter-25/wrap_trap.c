#include <stdio.h>

#define ROWS 3
#define SEATS_PER_ROW 4

int main(void)
{
    const int seats[ROWS][SEATS_PER_ROW] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12},
    };
    const int too_far = 4;

    printf("seats[0][%d] = %d\n", too_far, seats[0][too_far]);
    return 0;
}
