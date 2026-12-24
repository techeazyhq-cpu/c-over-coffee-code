#include <stdarg.h>
#include <stdio.h>

static double sum_doubles(const int count, ...)
{
    va_list dishes;
    va_start(dishes, count);

    double total = 0.0;
    for (int i = 0; i < count; i++) {
        total += va_arg(dishes, double);
    }

    va_end(dishes);
    return total;
}

int main(void)
{
    const float small = 1.5F;

    printf("doubles:           %.2f\n", sum_doubles(2, 1.5, 2.5));
    printf("a float is fine:   %.2f\n", sum_doubles(2, small, 2.5F));
    printf("an int is not:     %.2f\n", sum_doubles(2, 1, 2));
    return 0;
}
