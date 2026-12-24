#include <stdio.h>

enum light_state {
    LIGHT_RED,
    LIGHT_GREEN,
    LIGHT_YELLOW,
    LIGHT_STATE_COUNT
};

/* One text per enumerator. The [LIGHT_RED] = ... form says which slot
   each text belongs to, so the order of the lines cannot go wrong. */
static const char *const light_names[LIGHT_STATE_COUNT] = {
    [LIGHT_RED] = "red",
    [LIGHT_GREEN] = "green",
    [LIGHT_YELLOW] = "yellow",
};

static const char *light_name(const enum light_state light)
{
    if ((int)light < 0 || (int)light >= LIGHT_STATE_COUNT) {
        return "unknown";
    }
    return light_names[light];
}

static enum light_state next_light(const enum light_state light)
{
    switch (light) {
    case LIGHT_RED:
        return LIGHT_GREEN;
    case LIGHT_GREEN:
        return LIGHT_YELLOW;
    case LIGHT_YELLOW:
        return LIGHT_RED;
    case LIGHT_STATE_COUNT:
        break;
    }
    return LIGHT_RED;
}

int main(void)
{
    enum light_state light = LIGHT_RED;

    for (int step = 0; step < 4; step++) {
        printf("step %d: %s\n", step, light_name(light));
        light = next_light(light);
    }
    printf("a bad value prints as: %s\n", light_name((enum light_state)42));
    return 0;
}
