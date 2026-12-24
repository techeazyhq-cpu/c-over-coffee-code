#include <stdio.h>

static int next_number(int *const counter)
{
    *counter += 1;
    return *counter;
}

int main(void)
{
    int counter = 0;

    /* implementation-defined: the compiler must document its choice */
    printf("sizeof(long) = %zu\n", sizeof(long));
    printf("-8 >> 1      = %d\n", -8 >> 1);

    /* unspecified: any order is allowed, and it need not be the same twice */
    printf("first %d, second %d\n", next_number(&counter),
           next_number(&counter));
    return 0;
}
