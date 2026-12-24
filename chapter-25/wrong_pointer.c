#include <stdio.h>

#define ROWS 3
#define SEATS_PER_ROW 4

static void print_hall(const size_t rows, int **const seats)
{
    for (size_t row = 0; row < rows; row++) {
        for (size_t seat = 0; seat < SEATS_PER_ROW; seat++) {
            printf("%3d", seats[row][seat]);
        }
        printf("\n");
    }
}

int main(void)
{
    int seats[ROWS][SEATS_PER_ROW] = {
        {1, 0, 0, 1},
        {0, 1, 1, 0},
        {0, 0, 0, 1},
    };

    print_hall(ROWS, seats);
    return 0;
}
