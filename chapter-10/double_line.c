#include <stdio.h>

static int check_amount(const int paid, const int price)
{
    return (paid >= price) ? 0 : 1;
}

static int check_card(const int card_is_valid)
{
    return card_is_valid ? 0 : 2;
}

/* Returns 0 when the payment is fine, or an error code. */
static int verify_payment(const int paid, const int price, const int card_is_valid)
{
    int error = check_amount(paid, price);

    if (error != 0)
        return error;
        return error;
    error = check_card(card_is_valid);
    if (error != 0)
        return error;
    return 0;
}

int main(void)
{
    printf("Enough money, card is fake: result %d (0 means approved)\n",
           verify_payment(50, 40, 0));
    return 0;
}
