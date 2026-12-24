#ifndef BANK_H
#define BANK_H

#include <stdbool.h>

#include "cents.h"

/* An account. Its inside is private: use only the functions below. */
typedef struct bank_account bank_account_t;

typedef enum {
    BANK_OK,
    BANK_ERR_BAD_AMOUNT,
    BANK_ERR_NO_FUNDS,
    BANK_ERR_OVERFLOW
} bank_status_t;

/*
 * Opens an account for owner (the name is copied, and cut if too long).
 * Returns NULL if owner is NULL or memory is short.
 * The caller must give the account back with bank_close.
 */
bank_account_t *bank_open(const char *const owner);

/* Frees the account and sets the caller's pointer to NULL. NULL is fine. */
void bank_close(bank_account_t **const account);

/* The amount must be above zero. Nothing changes unless BANK_OK is returned. */
bank_status_t bank_deposit(bank_account_t *const account, const cents_t amount);
bank_status_t bank_withdraw(bank_account_t *const account,
                            const cents_t amount);

/* Adds interest to a positive balance. 100 basis points is 1 percent. */
bank_status_t bank_add_interest(bank_account_t *const account,
                                const int basis_points);

cents_t bank_balance(const bank_account_t *const account);
const char *bank_owner(const bank_account_t *const account);
int bank_transaction_count(const bank_account_t *const account);

/* How many accounts are open right now, in the whole program. */
int bank_open_accounts(void);

/* Checks the account's own rules. Meant for tests. */
bool bank_audit(const bank_account_t *const account);

/* A short sentence for a status. The text lives as long as the program. */
const char *bank_status_text(const bank_status_t status);

#endif /* BANK_H */
