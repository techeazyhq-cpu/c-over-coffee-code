#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

/* Average of `count` doubles. Every value must be a double (write 2.0, not 2).
 * For count == 0 there is nothing to average, so the answer is NAN (not a
 * number), and the caller can test it with isnan. */
static double average(const int count, ...)
{
    if (count <= 0) {
        return NAN;
    }
    va_list values;
    va_start(values, count);

    double total = 0.0;
    for (int i = 0; i < count; i++) {
        total += va_arg(values, double);
    }
    va_end(values);
    return total / count;
}

int main(void)
{
    printf("average(3, 3.5, 4.5, 5.5) = %.2f\n", average(3, 3.5, 4.5, 5.5));
    printf("average(1, 2.25)          = %.2f\n", average(1, 2.25));
    const double nothing = average(0);

    printf("average(0)                = %s\n", isnan(nothing) ? "nan (no values)" : "a number?");
    return EXIT_SUCCESS;
}
