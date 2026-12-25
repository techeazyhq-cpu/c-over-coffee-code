#include <stdio.h>
#include <stdlib.h>

static double sum_doubles_safe(const size_t count, const double values[])
{
    double total = 0.0;

    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

/* The values go into an array of double, so each one is converted to double
 * by the compiler: 1 becomes 1.0. A "..." function cannot do that. */
#define SUM_D(...)                                                       \
    sum_doubles_safe(sizeof((const double[]){ __VA_ARGS__ }) / sizeof(double), \
                     (const double[]){ __VA_ARGS__ })

int main(void)
{
    printf("SUM_D(1, 2, 3)       = %.2f\n", SUM_D(1, 2, 3));
    printf("SUM_D(1.5, 2, 2.25F) = %.2f\n", SUM_D(1.5, 2, 2.25F));
    printf("SUM_D(0.1, 0.2)      = %.2f\n", SUM_D(0.1, 0.2));
    return EXIT_SUCCESS;
}
