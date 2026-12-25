#include <stdio.h>

int main(void)
{
    const double half_by_number = 7 / 2.0;          /* way 1: change a number */
    const double half_by_cast = (double)7 / 2;      /* way 2: use a cast */

    printf("%.1f %.1f\n", half_by_number, half_by_cast);
    return 0;
}
