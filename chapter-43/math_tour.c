#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EPSILON 1e-9

static void show(const char label[], const double value, const int saved_errno)
{
    printf("%-14s = %-8g errno: %s\n", label, value,
           saved_errno == 0 ? "0" : strerror(saved_errno));
}

int main(void)
{
    printf("sqrt(144)      = %g\n", sqrt(144.0));
    printf("pow(2, 10)     = %g\n", pow(2.0, 10.0));
    printf("hypot(3, 4)    = %g\n", hypot(3.0, 4.0));
    printf("fmod(17.5, 5)  = %g\n", fmod(17.5, 5.0));
    printf("fabs(-6.25)    = %g\n", fabs(-6.25));
    printf("log10(1000)    = %g\n\n", log10(1000.0));

    errno = 0;
    double answer = sqrt(-1.0);
    show("sqrt(-1)", answer, errno);

    errno = 0;
    answer = log(0.0);
    show("log(0)", answer, errno);

    errno = 0;
    answer = pow(10.0, 400.0);
    show("pow(10, 400)", answer, errno);

    const double tenth_sum = 0.1 + 0.2;

    printf("\n0.1 + 0.2 == 0.3 ?        %s\n", tenth_sum == 0.3 ? "yes" : "no");
    printf("fabs(difference) < 1e-9 ? %s\n",
           fabs(tenth_sum - 0.3) < EPSILON ? "yes" : "no");
    printf("isnan(sqrt(-1)) ?         %s\n", isnan(sqrt(-1.0)) ? "yes" : "no");
    return EXIT_SUCCESS;
}
