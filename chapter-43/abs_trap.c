#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    const int smallest = INT_MIN;

    printf("abs(-5)       = %d\n", abs(-5));
    printf("abs(INT_MIN)  = %d\n", abs(smallest));
    return EXIT_SUCCESS;
}
