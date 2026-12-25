#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define TABLE_FROM 0.0
#define TABLE_TO 2.0
#define TABLE_STEP 0.5

typedef double (*math_fn_t)(double);

static double square(const double value)
{
    return value * value;
}

static void print_table(const char name[], const math_fn_t fn,
                        const double from, const double to, const double step)
{
    printf("%s\n", name);
    for (double x = from; x <= to + step / 2.0; x += step) {
        printf("  %4.2f -> %8.5f\n", x, fn(x));
    }
}

int main(void)
{
    print_table("sqrt", sqrt, TABLE_FROM, TABLE_TO, TABLE_STEP);
    print_table("sin", sin, TABLE_FROM, TABLE_TO, TABLE_STEP);
    print_table("square", square, TABLE_FROM, TABLE_TO, TABLE_STEP);
    return EXIT_SUCCESS;
}
