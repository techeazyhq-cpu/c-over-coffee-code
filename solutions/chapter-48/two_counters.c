#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "check.h"

#define THREAD_COUNT 4
#define ORDERS_PER_THREAD 1000000

/* Both counters belong together ("oat" + "none" = all orders so far), so ONE
 * mutex protects the pair. A reader who takes the lock sees a consistent
 * pair. With two mutexes a reader could see one counter updated and the
 * other not yet, and two locks bring the lock-order problem (deadlock). */
typedef struct {
    pthread_mutex_t lock;
    long oat_milk_orders;
    long no_milk_orders;
} tally_t;

static tally_t tally = { .lock = PTHREAD_MUTEX_INITIALIZER };

static bool wants_oat_milk(unsigned int *const state)
{
    *state = *state * 1103515245u + 12345u;
    return ((*state >> 16) & 1u) != 0;
}

static void *serve_orders(void *const arg)
{
    unsigned int state = *(const unsigned int *)arg;

    for (int i = 0; i < ORDERS_PER_THREAD; i++) {
        const bool oat = wants_oat_milk(&state);

        pthread_mutex_lock(&tally.lock);
        if (oat) {
            tally.oat_milk_orders++;
        } else {
            tally.no_milk_orders++;
        }
        pthread_mutex_unlock(&tally.lock);
    }
    return NULL;
}

int main(void)
{
    pthread_t threads[THREAD_COUNT];
    unsigned int seeds[THREAD_COUNT];

    for (int i = 0; i < THREAD_COUNT; i++) {
        seeds[i] = (unsigned int)i + 1u;
        check_pthread(pthread_create(&threads[i], NULL, serve_orders, &seeds[i]),
                      "pthread_create");
    }
    for (int i = 0; i < THREAD_COUNT; i++) {
        check_pthread(pthread_join(threads[i], NULL), "pthread_join");
    }
    const long all = (long)THREAD_COUNT * ORDERS_PER_THREAD;

    printf("oat milk %ld, no milk %ld, together %ld (expected %ld)\n",
           tally.oat_milk_orders, tally.no_milk_orders,
           tally.oat_milk_orders + tally.no_milk_orders, all);
    return tally.oat_milk_orders + tally.no_milk_orders == all
               ? EXIT_SUCCESS : EXIT_FAILURE;
}
