/* Exercise 37: a tip of 12.5% on a bill, rounded to whole cents with lround.
   The bill is turned into cents first, so 4.35 is not 434.99999... */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define CENTS_PER_DOLLAR 100.0
#define TIP_RATE 0.125

static int read_bill_cents(const char text[], long *const out_cents)
{
    char *end = NULL;
    const double dollars = strtod(text, &end);

    if (end == text || *end != '\0' || dollars < 0.0 || dollars > 1e9) {
        return 0;
    }
    *out_cents = lround(dollars * CENTS_PER_DOLLAR);
    return 1;
}

static long tip_cents(const long bill_cents)
{
    return lround((double)bill_cents * TIP_RATE);
}

int main(const int argc, char *const argv[])
{
    for (int i = 1; i < argc; i++) {
        long bill = 0;

        if (!read_bill_cents(argv[i], &bill)) {
            fprintf(stderr, "'%s' is not a bill\n", argv[i]);
            return EXIT_FAILURE;
        }

        const long tip = tip_cents(bill);

        printf("bill %ld.%02ld  tip %ld.%02ld  total %ld.%02ld\n", bill / 100, bill % 100,
               tip / 100, tip % 100, (bill + tip) / 100, (bill + tip) % 100);
    }
    return EXIT_SUCCESS;
}
