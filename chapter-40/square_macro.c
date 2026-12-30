#include <stdio.h>

#define SQUARE_PLAIN(x) x * x
#define SQUARE_BRACKETED(x) ((x) * (x))

static int ticket_counter = 0;

static int next_ticket(void)
{
    ticket_counter = ticket_counter + 1;
    return ticket_counter;
}

static inline int square(const int value)
{
    return value * value;
}

int main(void)
{
    const int x = 4;

    printf("PLAIN(x + 1)     = %d\n", SQUARE_PLAIN(x + 1));
    printf("BRACKETED(x + 1) = %d\n", SQUARE_BRACKETED(x + 1));

    printf("BRACKETED(next_ticket()) = %d\n",
           SQUARE_BRACKETED(next_ticket()));
    printf("tickets handed out: %d\n", ticket_counter);

    ticket_counter = 0;
    printf("square(next_ticket())    = %d\n", square(next_ticket()));
    printf("tickets handed out: %d\n", ticket_counter);
    return 0;
}
