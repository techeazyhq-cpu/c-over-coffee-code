#include <stdio.h>

#define NEWTON_SECONDS_PER_POUND_FORCE_SECOND 4.448222

/* The ground software reports in pound-force seconds. */
double thruster_impulse_pound_force_seconds(void)
{
    return 100.0;
}

/* The navigation software expects newton seconds. */
void update_course(const double impulse_newton_seconds)
{
    printf("Navigation uses an impulse of %.1f N*s\n", impulse_newton_seconds);
}

int main(void)
{
    const double reported = thruster_impulse_pound_force_seconds();

    printf("Ground software says: %.1f lbf*s\n", reported);

    printf("Unconverted: ");
    update_course(reported);

    printf("Converted:   ");
    update_course(reported * NEWTON_SECONDS_PER_POUND_FORCE_SECOND);
    return 0;
}
