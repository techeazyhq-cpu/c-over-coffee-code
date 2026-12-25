#include <stdio.h>
#include <stdlib.h>

typedef void (*event_callback_t)(void *context);

static event_callback_t saved_callback;
static void *saved_context;

static void count_event(void *const context)
{
    int *const times = context;

    (*times)++;
    printf("times = %d\n", *times);
}

static void register_counter(void)
{
    int times = 0;                      /* dies when this function returns */

    saved_callback = count_event;
    saved_context = &times;             /* BUG: a dangling pointer */
}

int main(void)
{
    register_counter();
    saved_callback(saved_context);      /* the context is gone */
    return EXIT_SUCCESS;
}
