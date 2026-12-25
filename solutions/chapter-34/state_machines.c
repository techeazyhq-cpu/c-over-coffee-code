#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TICKS_WALK 3
#define TICKS_FLASHING 2
#define TICKS_DONT_WALK 4
#define SIMULATION_TICKS 12
#define LINE_SIZE 32

/* ---- pedestrian light (same shape as light_sim.c) ---- */

typedef enum walk_state {
    WALK,
    FLASHING_DONT_WALK,
    DONT_WALK,
    WALK_STATE_COUNT
} walk_state_t;

static const char *const walk_names[WALK_STATE_COUNT] = {
    [WALK] = "WALK",
    [FLASHING_DONT_WALK] = "FLASHING",
    [DONT_WALK] = "DONT_WALK",
};

static const int walk_durations[WALK_STATE_COUNT] = {
    [WALK] = TICKS_WALK,
    [FLASHING_DONT_WALK] = TICKS_FLASHING,
    [DONT_WALK] = TICKS_DONT_WALK,
};

static walk_state_t next_walk_state(const walk_state_t state)
{
    switch (state) {
    case WALK:
        return FLASHING_DONT_WALK;
    case FLASHING_DONT_WALK:
        return DONT_WALK;
    case DONT_WALK:
        return WALK;
    case WALK_STATE_COUNT:
        break;
    }
    return DONT_WALK;
}

/* ---- vending machine ---- */

typedef enum machine_state {
    IDLE,
    HAS_COIN,
    DISPENSING,
    MACHINE_STATE_COUNT
} machine_state_t;

typedef enum machine_event {
    EVENT_COIN,
    EVENT_BUTTON,
    EVENT_DONE,
    MACHINE_EVENT_COUNT
} machine_event_t;

static const char *const machine_state_names[MACHINE_STATE_COUNT] = {
    [IDLE] = "idle", [HAS_COIN] = "has coin", [DISPENSING] = "dispensing",
};

static const char *const machine_event_names[MACHINE_EVENT_COUNT] = {
    [EVENT_COIN] = "coin", [EVENT_BUTTON] = "button", [EVENT_DONE] = "done",
};

/* A switch inside a switch: every (state, event) pair is decided here. */
static machine_state_t step(const machine_state_t state,
                            const machine_event_t event)
{
    switch (state) {
    case IDLE:
        switch (event) {
        case EVENT_COIN:
            return HAS_COIN;
        case EVENT_BUTTON:
        case EVENT_DONE:
        case MACHINE_EVENT_COUNT:
            return IDLE;
        }
        break;
    case HAS_COIN:
        switch (event) {
        case EVENT_BUTTON:
            return DISPENSING;
        case EVENT_COIN:
        case EVENT_DONE:
        case MACHINE_EVENT_COUNT:
            return HAS_COIN;
        }
        break;
    case DISPENSING:
        switch (event) {
        case EVENT_DONE:
            return IDLE;
        case EVENT_COIN:
        case EVENT_BUTTON:
        case MACHINE_EVENT_COUNT:
            return DISPENSING;
        }
        break;
    case MACHINE_STATE_COUNT:
        break;
    }
    return IDLE;
}

/* ---- menu ---- */

typedef enum menu_choice {
    MENU_ORDER = 1,
    MENU_BILL,
    MENU_QUIT
} menu_choice_t;

static void run_menu(void)
{
    char line[LINE_SIZE];
    menu_choice_t choice = MENU_ORDER;

    do {
        printf("1 order, 2 bill, 3 quit: ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            return;
        }

        char *end = NULL;
        const long number = strtol(line, &end, 10);

        if (end == line || number < MENU_ORDER || number > MENU_QUIT) {
            printf("please type 1, 2 or 3\n");
            continue;
        }
        choice = (menu_choice_t)number;
        switch (choice) {
        case MENU_ORDER:
            printf("taking an order\n");
            break;
        case MENU_BILL:
            printf("printing the bill\n");
            break;
        case MENU_QUIT:
            printf("goodbye\n");
            break;
        }
    } while (choice != MENU_QUIT);
}

int main(void)
{
    walk_state_t walk = WALK;
    int ticks_left = walk_durations[walk];

    for (int time = 0; time < SIMULATION_TICKS; time++) {
        printf("t=%2d  %-9s (%d left)\n", time, walk_names[walk], ticks_left);
        ticks_left--;
        if (ticks_left == 0) {
            walk = next_walk_state(walk);
            ticks_left = walk_durations[walk];
        }
    }

    const machine_event_t events[] = {EVENT_BUTTON, EVENT_COIN, EVENT_COIN,
                                      EVENT_BUTTON, EVENT_COIN, EVENT_DONE};
    machine_state_t state = IDLE;

    for (size_t index = 0; index < sizeof events / sizeof events[0]; index++) {
        const machine_state_t next = step(state, events[index]);

        printf("%-10s + %-6s -> %s\n", machine_state_names[state],
               machine_event_names[events[index]], machine_state_names[next]);
        state = next;
    }

    run_menu();
    return 0;
}
