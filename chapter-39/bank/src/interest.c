#include "bank.h"

#define BASIS_POINTS_PER_UNIT 10000

bank_status_t bank_add_interest(bank_account_t *const account,
                                const int basis_points)
{
    if (basis_points <= 0 || basis_points > BASIS_POINTS_PER_UNIT) {
        return BANK_ERR_BAD_AMOUNT;
    }

    const cents_t balance = bank_balance(account);
    const cents_t whole_part = balance / BASIS_POINTS_PER_UNIT * basis_points;
    const cents_t rest_part =
        balance % BASIS_POINTS_PER_UNIT * basis_points / BASIS_POINTS_PER_UNIT;
    const cents_t interest = whole_part + rest_part;

    if (interest == 0) {
        return BANK_OK;
    }
    return bank_deposit(account, interest);
}
