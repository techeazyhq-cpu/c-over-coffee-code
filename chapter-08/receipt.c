#include <stdio.h>

#define PAISE_PER_RUPEE 100

static void print_line(const char item_name[], const int quantity,
                       const int price_in_paise)
{
    const int total_in_paise = quantity * price_in_paise;
    const int rupees = total_in_paise / PAISE_PER_RUPEE;
    const int paise = total_in_paise % PAISE_PER_RUPEE;

    printf("%-14s x%2d %6d.%02d\n", item_name, quantity, rupees, paise);
}

int main(void)
{
    print_line("Filter coffee", 2, 4500);
    print_line("Tea", 1, 2000);
    print_line("Biscuit", 12, 550);
    return 0;
}
