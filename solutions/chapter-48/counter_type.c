#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include "check.h"

#define THREAD_COUNT 4
#define ADDS_PER_THREAD 500000

typedef struct {
    long value;
    pthread_mutex_t lock;               /* every counter has its own lock */
} counter_t;

static void counter_init(counter_t *const counter, const long start)
{
    counter->value = start;
    check_pthread(pthread_mutex_init(&counter->lock, NULL), "mutex_init");
}

static void counter_add(counter_t *const counter, const long amount)
{
    pthread_mutex_lock(&counter->lock);
    counter->value += amount;
    pthread_mutex_unlock(&counter->lock);
}

/* Not "const counter_t *": locking changes the mutex, so the counter is not
 * const here. The amount and the start values are const where we can. */
static long counter_get(counter_t *const counter)
{
    pthread_mutex_lock(&counter->lock);
    const long value = counter->value;
    pthread_mutex_unlock(&counter->lock);
    return value;
}

static void counter_destroy(counter_t *const counter)
{
    pthread_mutex_destroy(&counter->lock);
}

static void *add_many(void *const arg)
{
    counter_t *const counter = arg;

    for (int i = 0; i < ADDS_PER_THREAD; i++) {
        counter_add(counter, 1);
    }
    return NULL;
}

int main(void)
{
    counter_t counter;
    pthread_t threads[THREAD_COUNT];

    counter_init(&counter, 0);
    for (int i = 0; i < THREAD_COUNT; i++) {
        check_pthread(pthread_create(&threads[i], NULL, add_many, &counter),
                      "pthread_create");
    }
    for (int i = 0; i < THREAD_COUNT; i++) {
        check_pthread(pthread_join(threads[i], NULL), "pthread_join");
    }
    const long total = counter_get(&counter);

    printf("counter = %ld (expected %ld)\n", total,
           (long)THREAD_COUNT * ADDS_PER_THREAD);
    counter_destroy(&counter);
    return total == (long)THREAD_COUNT * ADDS_PER_THREAD ? EXIT_SUCCESS
                                                         : EXIT_FAILURE;
}
