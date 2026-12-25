#include "bank.h"

/*
 * Uses only the public interface. All the checks are made first, so that
 * the withdrawal and the deposit that follow cannot fail half way.
 */
bank_status_t bank_transfer(bank_account_t *const from, bank_account_t *const to,
                            const cents_t amount)
{
    if (from == to || amount <= 0) {
        return BANK_ERR_BAD_AMOUNT;
    }
    if (bank_is_frozen(from) || bank_is_frozen(to)) {
        return BANK_ERR_FROZEN;
    }
    if (amount > bank_balance(from)) {
        return BANK_ERR_NO_FUNDS;
    }
    if (bank_balance(to) > CENTS_MAX - amount) {
        return BANK_ERR_OVERFLOW;
    }

    const bank_status_t taken = bank_withdraw(from, amount);

    if (taken != BANK_OK) {
        return taken;
    }
    return bank_deposit(to, amount);
}
