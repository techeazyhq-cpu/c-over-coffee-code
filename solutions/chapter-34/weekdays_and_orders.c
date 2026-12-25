#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_SIZE 32

typedef enum weekday {
    MONDAY = 1,
    TUESDAY,
    WEDNESDAY,
    THURSDAY,
    FRIDAY,
    SATURDAY,
    SUNDAY,
    WEEKDAY_LAST = SUNDAY
} weekday_t;

static const char *const weekday_names[WEEKDAY_LAST + 1] = {
    [MONDAY] = "Monday",     [TUESDAY] = "Tuesday",   [WEDNESDAY] = "Wednesday",
    [THURSDAY] = "Thursday", [FRIDAY] = "Friday",     [SATURDAY] = "Saturday",
    [SUNDAY] = "Sunday",
};

static const char *weekday_name(const weekday_t day)
{
    if (day < MONDAY || day > WEEKDAY_LAST) {
        return "unknown";
    }
    return weekday_names[day];
}

static bool is_weekend(const weekday_t day)
{
    switch (day) {
    case SATURDAY:
    case SUNDAY:
        return true;
    case MONDAY:
    case TUESDAY:
    case WEDNESDAY:
    case THURSDAY:
    case FRIDAY:
        return false;
    }
    return false;
}

/* Version 1: a switch. Every line says what happens. Adding a day means
   adding a case (and -Wswitch tells you). */
static weekday_t next_day_switch(const weekday_t day)
{
    switch (day) {
    case MONDAY: return TUESDAY;
    case TUESDAY: return WEDNESDAY;
    case WEDNESDAY: return THURSDAY;
    case THURSDAY: return FRIDAY;
    case FRIDAY: return SATURDAY;
    case SATURDAY: return SUNDAY;
    case SUNDAY: return MONDAY;
    }
    return MONDAY;
}

/* Version 2: arithmetic. Shorter, but it silently depends on Monday being 1
   and on there being exactly WEEKDAY_LAST days. */
static weekday_t next_day_arithmetic(const weekday_t day)
{
    return (weekday_t)(day % WEEKDAY_LAST + 1);
}

typedef enum order_state {
    ORDER_PLACED,
    ORDER_BREWING,
    ORDER_READY,
    ORDER_SERVED,
    ORDER_STATE_COUNT
} order_state_t;

static const char *const order_state_names[ORDER_STATE_COUNT] = {
    [ORDER_PLACED] = "placed",
    [ORDER_BREWING] = "brewing",
    [ORDER_READY] = "ready",
    [ORDER_SERVED] = "served",
};

static order_state_t advance(const order_state_t state)
{
    return state == ORDER_SERVED ? ORDER_SERVED : (order_state_t)(state + 1);
}

/* The border: a number from outside becomes an enum only if it is valid. */
static bool order_state_from_int(const int number, order_state_t *const result)
{
    if (number < 0 || number >= ORDER_STATE_COUNT) {
        return false;
    }
    *result = (order_state_t)number;
    return true;
}

static bool read_line(char line[], const int size)
{
    if (fgets(line, size, stdin) == NULL) {
        return false;
    }
    line[strcspn(line, "\n")] = '\0';
    return true;
}

int main(void)
{
    for (weekday_t day = MONDAY; day <= WEEKDAY_LAST; day++) {
        printf("%-9s weekend: %d, next: %s / %s\n", weekday_name(day),
               is_weekend(day), weekday_name(next_day_switch(day)),
               weekday_name(next_day_arithmetic(day)));
    }

    printf("an order:");
    for (order_state_t state = ORDER_PLACED;; state = advance(state)) {
        printf(" %s", order_state_names[state]);
        if (state == ORDER_SERVED) {
            break;
        }
    }
    printf("\n");

    const int tests[] = {-1, 0, 3, 4, 999};

    for (size_t index = 0; index < sizeof tests / sizeof tests[0]; index++) {
        order_state_t state = ORDER_PLACED;
        const bool ok = order_state_from_int(tests[index], &state);

        printf("from_int(%d): %s\n", tests[index],
               ok ? order_state_names[state] : "not valid");
    }

    char line[LINE_SIZE];

    printf("state number? ");
    if (read_line(line, sizeof line)) {
        char *end = NULL;
        const long number = strtol(line, &end, 10);
        order_state_t state = ORDER_PLACED;

        if (end == line || *end != '\0' || number < 0 || number > ORDER_STATE_COUNT
            || !order_state_from_int((int)number, &state)) {
            printf("that is not a state\n");
        } else {
            printf("state %ld is %s\n", number, order_state_names[state]);
        }
    }
    return 0;
}
