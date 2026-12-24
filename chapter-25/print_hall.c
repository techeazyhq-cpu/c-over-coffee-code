#include <stdio.h>

#define ROWS 3
#define SEATS_PER_ROW 4

static void print_hall(const size_t rows, const int seats[][SEATS_PER_ROW])
{
    for (size_t row = 0; row < rows; row++) {
        for (size_t seat = 0; seat < SEATS_PER_ROW; seat++) {
            printf("%3d", seats[row][seat]);
        }
        printf("\n");
    }
}

static int count_booked(const size_t rows, const int seats[][SEATS_PER_ROW])
{
    int booked = 0;

    for (size_t row = 0; row < rows; row++) {
        for (size_t seat = 0; seat < SEATS_PER_ROW; seat++) {
            booked += seats[row][seat];
        }
    }
    return booked;
}

int main(void)
{
    const int seats[ROWS][SEATS_PER_ROW] = {
        {1, 0, 0, 1},
        {0, 1, 1, 0},
        {0, 0, 0, 1},
    };

    print_hall(ROWS, seats);
    printf("booked seats: %d\n", count_booked(ROWS, seats));
    return 0;
}
