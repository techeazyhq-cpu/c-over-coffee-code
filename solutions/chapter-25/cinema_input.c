#include <ctype.h>
#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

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

static int book_seat(char hall[const][SEATS_PER_ROW], const char row_letter, const int seat_number)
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

#define LINE_SIZE 16
#define DECIMAL_BASE 10

static size_t count_free(const char hall[const][SEATS_PER_ROW])
{
    size_t free_seats = 0;

    for (size_t row = 0; row < ROW_COUNT; row++) {
        for (size_t seat = 0; seat < SEATS_PER_ROW; seat++) {
            if (hall[row][seat] == FREE_SEAT) {
                free_seats++;
            }
        }
    }
    return free_seats;
}

/* Reads a request such as "B3". Returns 1 when the text has that shape. */
static int parse_request(const char *const text, char *const row_letter, int *const seat_number)
{
    char *end = NULL;

    if (!isalpha((unsigned char)text[0])) {
        return 0;
    }
    errno = 0;
    const long number = strtol(text + 1, &end, DECIMAL_BASE);

    if (end == text + 1 || *end != '\0' || errno == ERANGE || number < 0 || number > 99) {
        return 0;
    }
    *row_letter = (char)toupper((unsigned char)text[0]);
    *seat_number = (int)number;
    return 1;
}

int main(void)
{
    char hall[ROW_COUNT][SEATS_PER_ROW];
    char line[LINE_SIZE];

    clear_hall(hall);
    for (;;) {
        printf("Seat (for example B3), or quit: ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            break;
        }
        line[strcspn(line, "\n")] = '\0';
        if (strcmp(line, "quit") == 0) {
            break;
        }
        char row_letter = 'A';
        int seat_number = 0;

        if (!parse_request(line, &row_letter, &seat_number)) {
            printf("  I did not understand \"%s\".\n", line);
            continue;
        }
        printf("  seat %c%d: %s\n", row_letter, seat_number,
               describe(book_seat(hall, row_letter, seat_number)));
    }
    printf("\n");
    print_hall(hall);
    printf("free seats: %zu of %d\n", count_free(hall), ROW_COUNT * SEATS_PER_ROW);
    return 0;
}
