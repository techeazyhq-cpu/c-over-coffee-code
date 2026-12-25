#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VOUCHER_LIMIT_CENTS 1000
#define POINTS_LIMIT_CENTS 500
#define CARD_FIXED_FEE_CENTS 30
#define CARD_PERCENT 2

struct payment_method {
    const char *label;
    bool (*is_allowed)(int cents);
    int (*fee_for)(int cents);
};

static bool any_amount(const int cents)
{
    (void)cents;
    return true;
}

static bool small_amount(const int cents)
{
    return cents <= VOUCHER_LIMIT_CENTS;
}

static bool under_five(const int cents)
{
    return cents < POINTS_LIMIT_CENTS;
}

static int no_fee(const int cents)
{
    (void)cents;
    return 0;
}

static int card_fee(const int cents)
{
    return CARD_FIXED_FEE_CENTS + cents * CARD_PERCENT / 100;
}

static const struct payment_method methods[] = {
    { "cash",    any_amount,   no_fee },
    { "card",    any_amount,   card_fee },
    { "voucher", small_amount, no_fee },
    { "points",  under_five,   no_fee },
};

#define METHOD_COUNT (sizeof methods / sizeof methods[0])

typedef int (*fee_fn_t)(int);

/* The same function, written with the typedef. */
static fee_fn_t fee_rule_for(const char letter)
{
    return letter == 'c' ? card_fee : no_fee;
}

int main(void)
{
    const int bill_cents[] = { 450, 1250 };

    for (size_t b = 0; b < sizeof bill_cents / sizeof bill_cents[0]; b++) {
        printf("bill %d.%02d\n", bill_cents[b] / 100, bill_cents[b] % 100);
        for (size_t m = 0; m < METHOD_COUNT; m++) {
            if (methods[m].is_allowed(bill_cents[b])) {
                printf("  %-8s fee %2d cents\n", methods[m].label,
                       methods[m].fee_for(bill_cents[b]));
            } else {
                printf("  %-8s not allowed\n", methods[m].label);
            }
        }
    }
    printf("fee_rule_for('c') on 1250: %d\n", fee_rule_for('c')(1250));
    printf("fee_rule_for('x') on 1250: %d\n", fee_rule_for('x')(1250));
    return EXIT_SUCCESS;
}
