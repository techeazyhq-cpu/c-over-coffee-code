#ifndef LEAKY_H
#define LEAKY_H

typedef struct {
    long long balance_cents;
} leaky_account_t;

int leaky_withdraw(leaky_account_t *const account, const long long amount);

#endif /* LEAKY_H */
