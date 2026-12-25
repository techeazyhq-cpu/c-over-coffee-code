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
    if (account->frozen) {
        return BANK_ERR_FROZEN;
    }
    if (!amount_is_valid(amount)) {
        return BANK_ERR_BAD_AMOUNT;
    }
    if (account->balance > CENTS_MAX - amount) {
        return BANK_ERR_OVERFLOW;
    }
    account->balance += amount;
    account->deposit_count++;
    count_transaction(account);
    return BANK_OK;
}

bank_status_t bank_withdraw(bank_account_t *const account,
                            const cents_t amount)
{
    if (account->frozen) {
        return BANK_ERR_FROZEN;
    }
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

void bank_freeze(bank_account_t *const account)
{
    account->frozen = true;
}

void bank_unfreeze(bank_account_t *const account)
{
    account->frozen = false;
}

bool bank_is_frozen(const bank_account_t *const account)
{
    return account->frozen;
}

bool bank_rename(bank_account_t *const account, const char *const new_owner)
{
    if (new_owner == NULL) {
        return false;
    }
    copy_owner(account->owner, new_owner);
    return true;
}

int bank_history_count(const bank_account_t *const account)
{
    return account->deposit_count;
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
    case BANK_ERR_FROZEN:
        return "the account is frozen";
    }
    return "unknown status";
}
