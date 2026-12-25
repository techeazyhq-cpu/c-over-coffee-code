#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "bit_ops.h"

#define SEAT_COUNT 100U
#define SEAT_WORDS ((SEAT_COUNT + WORD_BITS - 1U) / WORD_BITS)
#define SEATS_PER_ROW 10U

typedef struct {
    uint32_t words[SEAT_WORDS];     /* bit on = booked */
} cinema_t;

static bool seat_is_valid(const unsigned int seat)
{
    return seat < SEAT_COUNT;
}

static bool seat_is_booked(const cinema_t *const cinema, const unsigned int seat)
{
    return seat_is_valid(seat)
           && test_bit(cinema->words[seat / WORD_BITS], seat % WORD_BITS);
}

/* Returns false when the seat does not exist or is already taken. */
static bool book_seat(cinema_t *const cinema, const unsigned int seat)
{
    if (!seat_is_valid(seat) || seat_is_booked(cinema, seat)) {
        return false;
    }
    cinema->words[seat / WORD_BITS] =
        set_bit(cinema->words[seat / WORD_BITS], seat % WORD_BITS);
    return true;
}

/* Returns false when the seat does not exist or was not booked. */
static bool cancel_seat(cinema_t *const cinema, const unsigned int seat)
{
    if (!seat_is_booked(cinema, seat)) {
        return false;
    }
    cinema->words[seat / WORD_BITS] =
        clear_bit(cinema->words[seat / WORD_BITS], seat % WORD_BITS);
    return true;
}

static unsigned int free_seats(const cinema_t *const cinema)
{
    unsigned int booked = 0;

    for (size_t word = 0; word < SEAT_WORDS; word++) {
        booked += count_bits(cinema->words[word]);
    }
    return SEAT_COUNT - booked;
}

static void print_hall(const cinema_t *const cinema)
{
    for (unsigned int seat = 0; seat < SEAT_COUNT; seat++) {
        putchar(seat_is_booked(cinema, seat) ? 'X' : '.');
        if ((seat + 1) % SEATS_PER_ROW == 0) {
            putchar('\n');
        }
    }
}

int main(void)
{
    cinema_t cinema = { .words = { 0 } };

    assert(free_seats(&cinema) == SEAT_COUNT);
    assert(book_seat(&cinema, 0));
    assert(book_seat(&cinema, 31));
    assert(book_seat(&cinema, 32));
    assert(book_seat(&cinema, 99));
    assert(!book_seat(&cinema, 32));        /* already taken */
    assert(!book_seat(&cinema, 100));       /* no such seat */
    assert(free_seats(&cinema) == 96);
    assert(cancel_seat(&cinema, 32));
    assert(!cancel_seat(&cinema, 32));      /* it is free now */
    assert(!cancel_seat(&cinema, 200));
    assert(!seat_is_booked(&cinema, 32));
    assert(seat_is_booked(&cinema, 99));
    assert(free_seats(&cinema) == 97);
    for (unsigned int seat = 0; seat < SEAT_COUNT; seat++) {
        book_seat(&cinema, seat);
    }
    assert(free_seats(&cinema) == 0);
    for (unsigned int seat = 1; seat < SEAT_COUNT; seat += 2) {
        cancel_seat(&cinema, seat);
    }
    printf("free seats after cancelling every odd seat: %u\n",
           free_seats(&cinema));
    print_hall(&cinema);
    return EXIT_SUCCESS;
}
