#include <stdio.h>

#define PAISE_PER_RUPEE 100

static int print_line(const char item_name[], const int quantity,
                      const int price_in_paise)
{
    const int total_in_paise = quantity * price_in_paise;

    printf("%-14s x%2d %6d.%02d\n", item_name, quantity,
           total_in_paise / PAISE_PER_RUPEE, total_in_paise % PAISE_PER_RUPEE);
    return total_in_paise;
}

int main(void)
{
    int grand_total = 0;

    grand_total += print_line("Filter coffee", 2, 4500);
    grand_total += print_line("Tea", 1, 2000);
    grand_total += print_line("Biscuit", 12, 550);
    printf("%-14s    %6d.%02d\n", "Total", grand_total / PAISE_PER_RUPEE,
           grand_total % PAISE_PER_RUPEE);
    return 0;
}
