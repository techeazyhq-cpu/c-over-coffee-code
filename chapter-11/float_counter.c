#include <stdio.h>

#define SAFETY_LIMIT 14

int main(void)
{
    double level = 0.0;
    int steps = 0;

    while (level != 1.0 && steps < SAFETY_LIMIT) {
        level += 0.1;
        steps++;
        printf("step %2d: level = %.17g\n", steps, level);
    }
    return 0;
}
