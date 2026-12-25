#include <stdio.h>

#define LAST_TICKET 100
#define VISIT_COUNT 5

/* after ticket 100 we start again at 1. */
static int next_ticket_number(void)
{
    static int last_ticket_number = 0;

    last_ticket_number = last_ticket_number % LAST_TICKET + 1;
    return last_ticket_number;
}

/* static keeps the count between calls. */
static void record_visit(void)
{
    static int visit_count = 0;

    visit_count++;
    printf("visit number %d\n", visit_count);
}

/* The same with an ordinary local: it starts again at 0 on every call. */
static void record_visit_auto(void)
{
    int visit_count = 0;

    visit_count++;
    printf("visit number %d (ordinary local)\n", visit_count);
}

/* a static counter inside a recursive function. */
static unsigned long long factorial(const int number)
{
    static int call_count = 0;

    call_count++;
    if (number <= 1) {
        printf("factorial made %d calls\n", call_count);
        return 1;
    }
    return (unsigned long long)number * factorial(number - 1);
}

int main(void)
{
    for (int i = 0; i < LAST_TICKET + 2; i++) {
        const int ticket = next_ticket_number();
        if (i >= LAST_TICKET - 1) {
            printf("ticket %d\n", ticket);
        }
    }
    for (int i = 0; i < VISIT_COUNT; i++) {
        record_visit();
    }
    record_visit_auto();
    record_visit_auto();
    printf("5! = %llu\n", factorial(5));
    return 0;
}
