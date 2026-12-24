#include <stdio.h>

#define SQUARE_BAD(x) x * x
#define SQUARE_OK(x) ((x) * (x))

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

    printf("SQUARE_BAD(x + 1) = %d\n", SQUARE_BAD(x + 1));
    printf("SQUARE_OK(x + 1)  = %d\n", SQUARE_OK(x + 1));

    printf("SQUARE_OK(next_ticket()) = %d\n", SQUARE_OK(next_ticket()));
    printf("tickets handed out: %d\n", ticket_counter);

    ticket_counter = 0;
    printf("square(next_ticket())    = %d\n", square(next_ticket()));
    printf("tickets handed out: %d\n", ticket_counter);
    return 0;
}
