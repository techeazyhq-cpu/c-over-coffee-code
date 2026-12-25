#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bank.h"

#define LONG_NAME_LENGTH 100

static bank_account_t *open_with(const cents_t deposit)
{
    bank_account_t *const account = bank_open("Test");

    assert(account != NULL);
    if (deposit > 0) {
        assert(bank_deposit(account, deposit) == BANK_OK);
    }
    return account;
}

static void test_transfer(void)
{
    bank_account_t *from = open_with(1000);
    bank_account_t *to = open_with(200);

    assert(bank_transfer(from, to, 300) == BANK_OK);
    assert(bank_balance(from) == 700 && bank_balance(to) == 500);

    assert(bank_transfer(from, to, 701) == BANK_ERR_NO_FUNDS);
    assert(bank_transfer(from, to, 0) == BANK_ERR_BAD_AMOUNT);
    assert(bank_transfer(from, from, 10) == BANK_ERR_BAD_AMOUNT);
    assert(bank_balance(from) == 700 && bank_balance(to) == 500);

    /* the receiving account would overflow: nothing may change */
    assert(bank_deposit(to, CENTS_MAX - 500) == BANK_OK);
    assert(bank_transfer(from, to, 1) == BANK_ERR_OVERFLOW);
    assert(bank_balance(from) == 700);

    bank_freeze(to);
    assert(bank_transfer(from, to, 1) == BANK_ERR_FROZEN);
    assert(bank_balance(from) == 700);
    bank_unfreeze(to);

    bank_close(&from);
    bank_close(&to);
}

static void test_fee_and_freeze(void)
{
    bank_account_t *account = open_with(100);

    assert(bank_fee_cents() == 25);
    assert(bank_apply_fee(account) == BANK_OK);
    assert(bank_balance(account) == 75);
    assert(bank_withdraw(account, 50) == BANK_OK);
    assert(bank_apply_fee(account) == BANK_OK);
    assert(bank_balance(account) == 0);
    assert(bank_apply_fee(account) == BANK_ERR_NO_FUNDS);

    bank_freeze(account);
    assert(bank_is_frozen(account));
    assert(bank_deposit(account, 10) == BANK_ERR_FROZEN);
    assert(bank_withdraw(account, 10) == BANK_ERR_FROZEN);
    assert(strcmp(bank_status_text(BANK_ERR_FROZEN), "the account is frozen") == 0);
    bank_unfreeze(account);
    assert(bank_deposit(account, 10) == BANK_OK);
    bank_close(&account);
}

static void test_rename_and_history(void)
{
    char long_name[LONG_NAME_LENGTH + 1];
    bank_account_t *account = open_with(0);

    memset(long_name, 'x', LONG_NAME_LENGTH);
    long_name[LONG_NAME_LENGTH] = '\0';
    assert(bank_rename(account, long_name));
    assert(strlen(bank_owner(account)) == 31);
    assert(bank_audit(account));
    assert(!bank_rename(account, NULL));
    assert(bank_rename(account, "Asha"));
    assert(strcmp(bank_owner(account), "Asha") == 0);

    assert(bank_history_count(account) == 0);
    assert(bank_deposit(account, 100) == BANK_OK);
    assert(bank_withdraw(account, 10) == BANK_OK);
    assert(bank_deposit(account, 5) == BANK_OK);
    assert(bank_history_count(account) == 2);
    assert(bank_transaction_count(account) == 3);
    bank_close(&account);
}

static void test_compare(void)
{
    bank_account_t *list[] = {open_with(300), open_with(100), open_with(500),
                              open_with(200)};
    const size_t count = sizeof list / sizeof list[0];

    assert(bank_compare_balance(list[1], list[0]) < 0);
    assert(bank_compare_balance(list[0], list[0]) == 0);
    assert(bank_compare_balance(list[2], list[0]) > 0);
    qsort(list, count, sizeof list[0], bank_compare_balance_qsort);
    for (size_t i = 0; i + 1 < count; i++) {
        assert(bank_balance(list[i]) <= bank_balance(list[i + 1]));
    }
    assert(bank_balance(list[0]) == 100 && bank_balance(list[3]) == 500);
    for (size_t i = 0; i < count; i++) {
        bank_close(&list[i]);
    }
}

int main(void)
{
    test_transfer();
    test_fee_and_freeze();
    test_rename_and_history();
    test_compare();
    assert(bank_open_accounts() == 0);
    puts("all extended tests passed");
    return 0;
}
