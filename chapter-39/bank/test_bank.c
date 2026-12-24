#include <assert.h>
#include <stdio.h>

#include "bank.h"

int main(void)
{
    bank_account_t *account = bank_open("Test");

    assert(account != NULL);
    assert(bank_deposit(account, 500) == BANK_OK);
    assert(bank_withdraw(account, 501) == BANK_ERR_NO_FUNDS);
    assert(bank_withdraw(account, 0) == BANK_ERR_BAD_AMOUNT);
    assert(bank_deposit(account, CENTS_MAX) == BANK_ERR_OVERFLOW);
    assert(bank_balance(account) == 500);
    assert(bank_transaction_count(account) == 1);
    assert(bank_audit(account));
    bank_close(&account);
    assert(account == NULL);
    assert(bank_open_accounts() == 0);
    bank_close(&account);
    puts("all tests passed");
    return 0;
}
