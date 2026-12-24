#include <stdio.h>
#include <math.h>

static int is_nearly_equal(const double first, const double second,
                           const double tolerance)
{
    return fabs(first - second) < tolerance;
}

int main(void)
{
    const double sum = 0.1 + 0.2;
    const double tolerance = 1e-9;

    if (is_nearly_equal(sum, 0.3, tolerance)) {
        printf("close enough: treat them as equal\n");
    } else {
        printf("really different\n");
    }
    return 0;
}
