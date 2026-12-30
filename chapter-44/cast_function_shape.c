#include <stdio.h>
#include <stdlib.h>

typedef int (*int_fn_t)(int);

static double half_of(const double value)
{
    return value / 2.0;
}

int main(void)
{
    const int_fn_t recast = (int_fn_t)half_of;

    printf("half_of(10.0)        = %.1f\n", half_of(10.0));
    printf("called as int -> int = %d\n", recast(10));
    return EXIT_SUCCESS;
}
