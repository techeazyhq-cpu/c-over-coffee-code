#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int main(const int argc, char *const argv[])
{
    const double value = (argc > 1) ? atof(argv[1]) : 2.0;

    printf("sqrt(%g) = %g\n", value, sqrt(value));
    return 0;
}
