#include <stdio.h>

#define LABEL_SIZE 8
#define START_CASH_CENTS 5000

typedef struct till {
    char label[LABEL_SIZE];
    int cash_cents;
} till_t;

static void set_label(till_t *const till, const char text[])
{
    int i = 0;

    while (text[i] != '\0' && i < LABEL_SIZE - 1) {
        till->label[i] = text[i];
        i++;
    }
    till->label[i] = '\0';
}

int main(void)
{
    till_t till = {"Front", START_CASH_CENTS};

    printf("cash before: %d\n", till.cash_cents);
    set_label(&till, "Window-seat");
    printf("label: %s\n", till.label);
    printf("cash after:  %d\n", till.cash_cents);
    return 0;
}
