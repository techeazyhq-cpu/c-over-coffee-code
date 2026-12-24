#include "bank.h"
#include "bank_internal.h"

bool bank_audit(const bank_account_t *const account)
{
    return account->owner != NULL && account->total_out <= account->total_in
           && account->deposits >= 0 && account->withdrawals >= 0;
}
