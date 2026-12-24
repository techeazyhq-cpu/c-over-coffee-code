#include "bank.h"

#include <stdlib.h>
#include <string.h>

#include "bank_internal.h"

static int open_accounts = 0;

static bool amount_is_valid(const cents_t amount)
{
    return amount > 0;
}

static char *copy_owner(const char *const owner)
{
    const size_t size = strlen(owner) + 1;
    char *const copy = malloc(size);

    if (copy != NULL) {
        memcpy(copy, owner, size);
    }
    return copy;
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
    account->owner = copy_owner(owner);
    if (account->owner == NULL) {
        free(account);
        return NULL;
    }
    open_accounts++;
    return account;
}

void bank_close(bank_account_t **const account)
{
    if (account == NULL || *account == NULL) {
        return;
    }
    free((*account)->owner);
    free(*account);
    *account = NULL;
    open_accounts--;
}

bank_status_t bank_deposit(bank_account_t *const account, const cents_t amount)
{
    if (!amount_is_valid(amount)) {
        return BANK_ERR_BAD_AMOUNT;
    }
    if (account->total_in > CENTS_MAX - amount) {
        return BANK_ERR_OVERFLOW;
    }
    account->total_in += amount;
    account->deposits++;
    return BANK_OK;
}

bank_status_t bank_withdraw(bank_account_t *const account,
                            const cents_t amount)
{
    if (!amount_is_valid(amount)) {
        return BANK_ERR_BAD_AMOUNT;
    }
    if (amount > bank_balance(account)) {
        return BANK_ERR_NO_FUNDS;
    }
    account->total_out += amount;
    account->withdrawals++;
    return BANK_OK;
}

cents_t bank_balance(const bank_account_t *const account)
{
    return account->total_in - account->total_out;
}

const char *bank_owner(const bank_account_t *const account)
{
    return account->owner;
}

int bank_transaction_count(const bank_account_t *const account)
{
    return account->deposits + account->withdrawals;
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
