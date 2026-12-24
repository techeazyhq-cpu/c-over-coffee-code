#include <stdio.h>

#define LIGHT_RED 0
#define LIGHT_GREEN 1
#define LIGHT_YELLOW 2

static int next_light(const int light)
{
    if (light == LIGHT_RED) {
        return LIGHT_GREEN;
    }
    if (light == LIGHT_GREEN) {
        return LIGHT_YELLOW;
    }
    return LIGHT_RED;
}

int main(void)
{
    int light = LIGHT_RED;

    for (int step = 0; step < 4; step++) {
        printf("step %d: light is %d\n", step, light);
        light = next_light(light);
    }
    return 0;
}
