#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int main(const int argc, char *const argv[])
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s base exponent\n", argv[0]);
        return EXIT_FAILURE;
    }
    const double base = strtod(argv[1], NULL);
    const double exponent = strtod(argv[2], NULL);

    printf("%g to the power %g is %g\n", base, exponent, pow(base, exponent));
    return EXIT_SUCCESS;
}
