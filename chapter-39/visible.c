#include "visible.h"

int visible_withdraw(visible_account_t *const account, const long long amount)
{
    if (amount > account->balance_cents) {
        return -1;
    }
    account->balance_cents -= amount;
    return 0;
}
