#include <stdio.h>

#include "visible.h"

int main(void)
{
    visible_account_t account = {100};

    account.balance_cents = 1000000;
    printf("withdraw 5000.00: %d\n", visible_withdraw(&account, 500000));
    printf("balance: %lld\n", account.balance_cents);
    return 0;
}
