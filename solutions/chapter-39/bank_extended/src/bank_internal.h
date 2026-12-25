#ifndef BANK_INTERNAL_H
#define BANK_INTERNAL_H

/* Private to the library. This file is never copied to users. */

#include "bank.h"

#define BANK_OWNER_MAX 32

struct bank_account {
    char owner[BANK_OWNER_MAX];
    cents_t balance;
    int transaction_count;
    int deposit_count;
    bool frozen;
};

#endif /* BANK_INTERNAL_H */
