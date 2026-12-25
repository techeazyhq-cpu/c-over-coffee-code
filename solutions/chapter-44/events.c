#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_HANDLERS 8

enum event {
    EVENT_ORDER_PLACED,
    EVENT_ORDER_PAID,
    EVENT_COUNT
};

typedef void (*event_callback_t)(void *context);

struct handler {
    enum event event;
    event_callback_t callback;
    void *context;
};

static struct handler handlers[MAX_HANDLERS];
static size_t handler_count = 0;

static bool register_handler(const enum event event,
                             const event_callback_t callback,
                             void *const context)
{
    if (handler_count == MAX_HANDLERS) {
        return false;                   /* the table is full */
    }
    handlers[handler_count].event = event;
    handlers[handler_count].callback = callback;
    handlers[handler_count].context = context;
    handler_count++;
    return true;
}

static void fire(const enum event event)
{
    for (size_t i = 0; i < handler_count; i++) {
        if (handlers[i].event == event) {
            handlers[i].callback(handlers[i].context);
        }
    }
}

struct counter {
    const char *label;
    int times;
};

static void count_event(void *const context)
{
    struct counter *const counter = context;

    counter->times++;
    printf("%s: %d\n", counter->label, counter->times);
}

static void say_thanks(void *const context)
{
    (void)context;                      /* this handler needs no context */
    puts("thank you!");
}

int main(void)
{
    /* The contexts live in main, so they outlive every call to fire. */
    struct counter placed = { "orders placed", 0 };
    struct counter paid = { "orders paid", 0 };

    register_handler(EVENT_ORDER_PLACED, count_event, &placed);
    register_handler(EVENT_ORDER_PAID, count_event, &paid);
    register_handler(EVENT_ORDER_PAID, say_thanks, NULL);

    fire(EVENT_ORDER_PLACED);
    fire(EVENT_ORDER_PLACED);
    fire(EVENT_ORDER_PAID);
    for (size_t i = handler_count; i < MAX_HANDLERS; i++) {
        register_handler(EVENT_ORDER_PAID, say_thanks, NULL);
    }
    printf("ninth handler accepted: %d\n",
           register_handler(EVENT_ORDER_PAID, say_thanks, NULL));
    return EXIT_SUCCESS;
}
