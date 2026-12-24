#include "bank.h"

#include <stdio.h>
#include <stdlib.h>

#include "bank_internal.h"

static int open_accounts = 0;

static bool amount_is_valid(const cents_t amount)
{
    return amount > 0;
}

static void copy_owner(char *const destination, const char *const owner)
{
    snprintf(destination, BANK_OWNER_MAX, "%s", owner);
}

static void count_transaction(bank_account_t *const account)
{
    account->transaction_count++;
}

bank_account_t *bank_open(const char *const owner)
{
    if (owner == NULL) {
        return NULL;
    }

    bank_account_t *const account = calloc(1, sizeof *account);

    if (account == NULL) {
        return NULL;
    }
    copy_owner(account->owner, owner);
    open_accounts++;
    return account;
}

void bank_close(bank_account_t **const account)
{
    if (account == NULL || *account == NULL) {
        return;
    }
    free(*account);
    *account = NULL;
    open_accounts--;
}

bank_status_t bank_deposit(bank_account_t *const account, const cents_t amount)
{
    if (!amount_is_valid(amount)) {
        return BANK_ERR_BAD_AMOUNT;
    }
    if (account->balance > CENTS_MAX - amount) {
        return BANK_ERR_OVERFLOW;
    }
    account->balance += amount;
    count_transaction(account);
    return BANK_OK;
}

bank_status_t bank_withdraw(bank_account_t *const account,
                            const cents_t amount)
{
    if (!amount_is_valid(amount)) {
        return BANK_ERR_BAD_AMOUNT;
    }
    if (amount > account->balance) {
        return BANK_ERR_NO_FUNDS;
    }
    account->balance -= amount;
    count_transaction(account);
    return BANK_OK;
}

cents_t bank_balance(const bank_account_t *const account)
{
    return account->balance;
}

const char *bank_owner(const bank_account_t *const account)
{
    return account->owner;
}

int bank_transaction_count(const bank_account_t *const account)
{
    return account->transaction_count;
}

int bank_open_accounts(void)
{
    return open_accounts;
}

const char *bank_status_text(const bank_status_t status)
{
    switch (status) {
    case BANK_OK:
        return "ok";
    case BANK_ERR_BAD_AMOUNT:
        return "the amount must be above zero";
    case BANK_ERR_NO_FUNDS:
        return "not enough money in the account";
    case BANK_ERR_OVERFLOW:
        return "the balance would be too large";
    }
    return "unknown status";
}
