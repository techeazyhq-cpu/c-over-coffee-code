#include <stdio.h>

#define PAISE_PER_RUPEE 100

int main(void)
{
    int cups = 0;
    double price_in_rupees = 0.0;

    printf("Number of cups: ");
    if (scanf("%d", &cups) != 1 || cups < 0) {
        printf("That was not a number of cups.\n");
        return 1;
    }
    printf("Price of one cup in rupees: ");
    if (scanf("%lf", &price_in_rupees) != 1 || price_in_rupees < 0.0) {
        printf("That was not a price.\n");
        return 1;
    }

    /* Count whole paise in an integer, as in Chapter 7. */
    const long price_in_paise = (long)(price_in_rupees * PAISE_PER_RUPEE + 0.5);
    const long total_in_paise = cups * price_in_paise;

    printf("%d x %ld.%02ld = %ld.%02ld rupees\n", cups,
           price_in_paise / PAISE_PER_RUPEE, price_in_paise % PAISE_PER_RUPEE,
           total_in_paise / PAISE_PER_RUPEE, total_in_paise % PAISE_PER_RUPEE);
    return 0;
}
