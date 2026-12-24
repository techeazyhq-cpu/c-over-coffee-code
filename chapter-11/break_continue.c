#include <stdio.h>

#define POT_ML 700
#define CUP_ML 200
#define LAST_TICKET 8
#define TAKEAWAY_EVERY 3

static void pour_cups(const int pot_ml)
{
    int ml_left = pot_ml;

    for (int cup = 1; ; cup++) {
        if (ml_left < CUP_ML) {
            printf("Pot is nearly empty (%d ml). Stop pouring.\n", ml_left);
            break;
        }
        ml_left -= CUP_ML;
        printf("Cup %d poured, %d ml left\n", cup, ml_left);
    }
}

static void call_tickets(void)
{
    for (int ticket = 1; ticket <= LAST_TICKET; ticket++) {
        if (ticket % TAKEAWAY_EVERY == 0) {
            continue;
        }
        printf("Ticket %d, your table is ready\n", ticket);
    }
}

int main(void)
{
    pour_cups(POT_ML);
    call_tickets();
    return 0;
}
