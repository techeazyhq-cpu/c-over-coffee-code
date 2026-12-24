#include <stdio.h>

int next_ticket_number(void)
{
    static int last_ticket_number = 0;

    last_ticket_number++;
    return last_ticket_number;
}

int main(void)
{
    printf("Ticket %d for Narmadha\n", next_ticket_number());
    printf("Ticket %d for Vasanth\n", next_ticket_number());
    printf("Ticket %d for the next guest\n", next_ticket_number());
    return 0;
}
