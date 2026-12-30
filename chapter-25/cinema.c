#include <stdio.h>

#define ROW_COUNT 4
#define SEATS_PER_ROW 6
#define FREE_SEAT '.'
#define TAKEN_SEAT 'X'
#define FIRST_ROW_LETTER 'A'

#define BOOKING_OK 0
#define BOOKING_NO_SUCH_SEAT 1
#define BOOKING_ALREADY_TAKEN 2

static void clear_hall(char hall[const][SEATS_PER_ROW])
{
    for (size_t row = 0; row < ROW_COUNT; row++) {
        for (size_t seat = 0; seat < SEATS_PER_ROW; seat++) {
            hall[row][seat] = FREE_SEAT;
        }
    }
}

static int book_seat(char hall[const][SEATS_PER_ROW],
                     const char row_letter, const int seat_number)
{
    const int row = row_letter - FIRST_ROW_LETTER;
    const int seat = seat_number - 1;

    if (row < 0 || row >= ROW_COUNT || seat < 0 || seat >= SEATS_PER_ROW) {
        return BOOKING_NO_SUCH_SEAT;
    }
    if (hall[row][seat] == TAKEN_SEAT) {
        return BOOKING_ALREADY_TAKEN;
    }
    hall[row][seat] = TAKEN_SEAT;
    return BOOKING_OK;
}

static void print_hall(const char hall[const][SEATS_PER_ROW])
{
    printf("      screen\n   ");
    for (size_t seat = 0; seat < SEATS_PER_ROW; seat++) {
        printf(" %zu", seat + 1);
    }
    printf("\n");
    for (size_t row = 0; row < ROW_COUNT; row++) {
        printf(" %c ", (char)(FIRST_ROW_LETTER + row));
        for (size_t seat = 0; seat < SEATS_PER_ROW; seat++) {
            printf(" %c", hall[row][seat]);
        }
        printf("\n");
    }
}

static const char *describe(const int result)
{
    switch (result) {
    case BOOKING_OK:
        return "booked";
    case BOOKING_NO_SUCH_SEAT:
        return "there is no such seat";
    default:
        return "already taken";
    }
}

int main(void)
{
    char hall[ROW_COUNT][SEATS_PER_ROW];
    clear_hall(hall);

    const char requested_row[] = {'B', 'B', 'B', 'D', 'E', 'A'};
    const int requested_seat[] = {3, 4, 3, 6, 1, 7};
    const size_t request_count = sizeof requested_row / sizeof requested_row[0];

    for (size_t i = 0; i < request_count; i++) {
        const int result = book_seat(hall, requested_row[i], requested_seat[i]);
        printf("seat %c%d: %s\n", requested_row[i], requested_seat[i],
               describe(result));
    }
    printf("\n");
    print_hall(hall);
    return 0;
}
