#include <stdio.h>

#define TOTAL_STEPS 10

int main(void)
{
    for (int step = 1; step <= TOTAL_STEPS; step++) {
        const double level = step / 10.0;
        printf("step %2d: level = %.17g\n", step, level);
    }
    return 0;
}
