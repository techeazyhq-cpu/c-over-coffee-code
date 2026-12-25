#include "bank.h"

int bank_compare_balance(const bank_account_t *const a,
                         const bank_account_t *const b)
{
    const cents_t first = bank_balance(a);
    const cents_t second = bank_balance(b);

    return (first > second) - (first < second);
}

/* qsort passes a pointer to each ELEMENT. The elements are account
   pointers, so each argument is really a bank_account_t *const *. */
int bank_compare_balance_qsort(const void *const left, const void *const right)
{
    bank_account_t *const *const first = left;
    bank_account_t *const *const second = right;

    return bank_compare_balance(*first, *second);
}
