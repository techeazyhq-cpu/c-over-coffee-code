#include <stdio.h>

/* 0 = red, 1 = green, 2 = yellow. Who remembers that in a month? */
static int next_light(const int light)
{
    if (light == 0) {
        return 1;
    }
    if (light == 1) {
        return 2;
    }
    return 0;
}

int main(void)
{
    int light = 0;

    for (int step = 0; step < 4; step++) {
        printf("step %d: light is %d\n", step, light);
        light = next_light(light);
    }
    return 0;
}
