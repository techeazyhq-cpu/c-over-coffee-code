#include <stdio.h>
#include <stdlib.h>

#include "cost.h"

int main(const int argc, char *const argv[])
{
    const int cups = (argc > 1) ? atoi(argv[1]) : 3;

    printf("%d\n", cost_of_cups(cups));
    return 0;
}
