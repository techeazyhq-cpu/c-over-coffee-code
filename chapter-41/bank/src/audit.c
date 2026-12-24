#include <string.h>

#include "bank.h"
#include "bank_internal.h"

bool bank_audit(const bank_account_t *const account)
{
    const bool owner_is_text =
        memchr(account->owner, '\0', BANK_OWNER_MAX) != NULL;

    return owner_is_text && account->balance >= 0
           && account->transaction_count >= 0;
}
