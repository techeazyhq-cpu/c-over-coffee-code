#include "bank.h"

#define MONTHLY_FEE_CENTS 25     /* private: users call bank_fee_cents() */

cents_t bank_fee_cents(void)
{
    return MONTHLY_FEE_CENTS;
}

bank_status_t bank_apply_fee(bank_account_t *const account)
{
    return bank_withdraw(account, bank_fee_cents());
}
