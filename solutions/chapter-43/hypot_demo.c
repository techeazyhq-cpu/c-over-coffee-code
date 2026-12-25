/* Exercise 45: distance with hypot, and why the "obvious" formula fails. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static double distance(const double x1, const double y1, const double x2, const double y2)
{
    return hypot(x2 - x1, y2 - y1);
}

static double distance_naive(const double x1, const double y1, const double x2, const double y2)
{
    const double dx = x2 - x1;
    const double dy = y2 - y1;

    return sqrt(dx * dx + dy * dy);
}

int main(void)
{
    printf("(0,0) to (3,4):        hypot %g, naive %g\n", distance(0, 0, 3, 4), distance_naive(0, 0, 3, 4));
    printf("(0,0) to (1e200,1e200): hypot %g, naive %g\n", distance(0, 0, 1e200, 1e200),
           distance_naive(0, 0, 1e200, 1e200));
    printf("(0,0) to (1e-200,1e-200): hypot %g, naive %g\n", distance(0, 0, 1e-200, 1e-200),
           distance_naive(0, 0, 1e-200, 1e-200));
    return EXIT_SUCCESS;
}
