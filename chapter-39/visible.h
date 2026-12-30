#ifndef VISIBLE_H
#define VISIBLE_H

typedef struct {
    long long balance_cents;
} visible_account_t;

int visible_withdraw(visible_account_t *const account, const long long amount);

#endif /* VISIBLE_H */
