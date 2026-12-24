#ifndef BANK_INTERNAL_H
#define BANK_INTERNAL_H

/* Version 2: the inside is different. The public header is the same. */

#include "bank.h"

struct bank_account {
    char *owner;
    cents_t total_in;
    cents_t total_out;
    int deposits;
    int withdrawals;
};

#endif /* BANK_INTERNAL_H */
