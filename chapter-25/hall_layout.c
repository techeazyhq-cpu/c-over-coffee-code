#include <stddef.h>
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

    printf("sizeof seats       = %zu bytes\n", sizeof seats);
    printf("sizeof seats[0]    = %zu bytes\n", sizeof seats[0]);
    printf("sizeof seats[0][0] = %zu bytes\n", sizeof seats[0][0]);
    printf("\n");

    for (size_t row = 0; row < ROWS; row++) {
        for (size_t seat = 0; seat < SEATS_PER_ROW; seat++) {
            const ptrdiff_t offset = (const char *)&seats[row][seat]
                                     - (const char *)&seats[0][0];
            printf("seats[%zu][%zu] = %2d   byte offset %2td"
                   "   row * %d + seat = %zu\n",
                   row, seat, seats[row][seat], offset, SEATS_PER_ROW,
                   row * SEATS_PER_ROW + seat);
        }
    }
    return 0;
}
