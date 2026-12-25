#include <stdio.h>

#include "bank.h"

int main(void)
{
    bank_account_t *account = bank_open("Narmadha");

    account->balance = 1000000;
    printf("%zu\n", sizeof(bank_account_t));
    bank_close(&account);
    return 0;
}
