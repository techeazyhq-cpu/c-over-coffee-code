#include <stdio.h>

#define ROWS 3
#define SEATS_PER_ROW 4

int main(void)
{
    int seats[ROWS][SEATS_PER_ROW] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12},
    };

    int (*const row_slip)[SEATS_PER_ROW] = seats;

    printf("seats          = %p\n", (const void *)seats);
    printf("seats + 1      = %p\n", (const void *)(seats + 1));
    printf("seats + 2      = %p\n", (const void *)(seats + 2));
    printf("sizeof *row_slip = %zu bytes (one whole row)\n", sizeof *row_slip);
    printf("(*(row_slip + 1))[2] = %d\n", (*(row_slip + 1))[2]);
    printf("seats[1][2]          = %d\n", seats[1][2]);
    return 0;
}
