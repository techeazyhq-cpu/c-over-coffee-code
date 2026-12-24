#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define VALUE_COUNT 6

int main(void)
{
    const double values[VALUE_COUNT] = { 2.5, 3.5, 2.4, -2.5, -2.4, 7.0 };

    printf("%6s %6s %6s %6s %6s\n", "value", "floor", "ceil", "trunc",
           "round");
    for (size_t i = 0; i < VALUE_COUNT; i++) {
        printf("%6.1f %6.1f %6.1f %6.1f %6.1f\n", values[i],
               floor(values[i]), ceil(values[i]), trunc(values[i]),
               round(values[i]));
    }

    const double price_in_dollars = 4.35;
    const double wrong_cents = price_in_dollars * 100.0;

    printf("\n4.35 * 100 = %.17g\n", wrong_cents);
    printf("(int) cast  = %d\n", (int)wrong_cents);
    printf("lround      = %ld\n", lround(wrong_cents));
    return EXIT_SUCCESS;
}
