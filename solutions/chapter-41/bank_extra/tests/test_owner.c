#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "bank.h"

int main(void)
{
    bank_account_t *account = bank_open("Narmadha");

    assert(account != NULL);
    assert(strcmp(bank_owner(account), "Narmadha") == 0);
    assert(bank_transaction_count(account) == 0);
    bank_close(&account);
    puts("test_owner: ok");
    return 0;
}
