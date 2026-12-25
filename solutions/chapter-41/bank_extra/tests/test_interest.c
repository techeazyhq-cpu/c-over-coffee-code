#include <assert.h>
#include <stdio.h>

#include "bank.h"

#define DEPOSIT_CENTS 10000
#define RATE_BASIS_POINTS 250
#define EXPECTED_CENTS 10250

int main(void)
{
    bank_account_t *account = bank_open("Test");

    assert(account != NULL);
    assert(bank_deposit(account, DEPOSIT_CENTS) == BANK_OK);
    assert(bank_add_interest(account, RATE_BASIS_POINTS) == BANK_OK);
    assert(bank_balance(account) == EXPECTED_CENTS);
    bank_close(&account);
    puts("test_interest: ok");
    return 0;
}
