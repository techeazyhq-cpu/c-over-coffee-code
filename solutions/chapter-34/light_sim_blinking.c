#include <stdio.h>

#define TICKS_RED 3
#define TICKS_GREEN 4
#define TICKS_YELLOW 1
#define TICKS_BLINKING 2
#define SIMULATION_TICKS 16

typedef enum light_state {
    LIGHT_RED,
    LIGHT_GREEN,
    LIGHT_YELLOW,
    LIGHT_BLINKING,
    LIGHT_STATE_COUNT
} light_state_t;

typedef struct light {
    light_state_t state;
    int ticks_left;
} light_t;

static const char *const light_names[LIGHT_STATE_COUNT] = {
    [LIGHT_RED] = "RED",
    [LIGHT_GREEN] = "GREEN",
    [LIGHT_YELLOW] = "YELLOW",
    [LIGHT_BLINKING] = "BLINK",
};

static const int light_durations[LIGHT_STATE_COUNT] = {
    [LIGHT_RED] = TICKS_RED,
    [LIGHT_GREEN] = TICKS_GREEN,
    [LIGHT_YELLOW] = TICKS_YELLOW,
    [LIGHT_BLINKING] = TICKS_BLINKING,
};

static light_state_t next_state(const light_state_t state)
{
    switch (state) {
    case LIGHT_RED:
        return LIGHT_GREEN;
    case LIGHT_GREEN:
        return LIGHT_YELLOW;
    case LIGHT_YELLOW:
        return LIGHT_BLINKING;
    case LIGHT_BLINKING:
        return LIGHT_RED;
    case LIGHT_STATE_COUNT:
        break;
    }
    return LIGHT_RED;
}

static light_t make_light(const light_state_t state)
{
    const light_t light = {state, light_durations[state]};

    return light;
}

static void tick(light_t *const light)
{
    light->ticks_left--;
    if (light->ticks_left == 0) {
        *light = make_light(next_state(light->state));
    }
}

static const char *car_advice(const light_t *const light)
{
    switch (light->state) {
    case LIGHT_RED:
        return "stop";
    case LIGHT_GREEN:
        return "go";
    case LIGHT_YELLOW:
        return "slow down";
    case LIGHT_BLINKING:
        return "take care";
    case LIGHT_STATE_COUNT:
        break;
    }
    return "unknown";
}

int main(void)
{
    light_t light = make_light(LIGHT_RED);

    for (int time = 0; time < SIMULATION_TICKS; time++) {
        printf("t=%2d  %-6s (%d left)  %s\n", time, light_names[light.state],
               light.ticks_left, car_advice(&light));
        tick(&light);
    }
    return 0;
}
