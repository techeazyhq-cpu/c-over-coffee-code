#define _POSIX_C_SOURCE 200809L
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "check.h"

#define THREAD_COUNT 4
#define ROUNDS 20
#define NS_PER_US 1000.0

static pthread_barrier_t barrier;
static struct timespec started[THREAD_COUNT];

typedef struct {
    int number;
    int use_barrier;
} start_t;

static void *begin_work(void *const arg)
{
    const start_t *const start = arg;

    if (start->use_barrier) {
        pthread_barrier_wait(&barrier);   /* nobody passes until all four are here */
    }
    clock_gettime(CLOCK_MONOTONIC, &started[start->number]);
    return NULL;
}

static double ns_of(const struct timespec t)
{
    return (double)t.tv_sec * 1e9 + (double)t.tv_nsec;
}

/* The spread: the last start time minus the first one, in microseconds. */
static double run_once(const int use_barrier)
{
    pthread_t threads[THREAD_COUNT];
    start_t starts[THREAD_COUNT];

    if (use_barrier) {
        pthread_barrier_init(&barrier, NULL, THREAD_COUNT);
    }
    for (int i = 0; i < THREAD_COUNT; i++) {
        starts[i] = (start_t){ .number = i, .use_barrier = use_barrier };
        check_pthread(pthread_create(&threads[i], NULL, begin_work, &starts[i]),
                      "create");
        nanosleep(&(const struct timespec){ .tv_nsec = 20000 }, NULL);  /* slow creation */
    }
    for (int i = 0; i < THREAD_COUNT; i++) {
        check_pthread(pthread_join(threads[i], NULL), "join");
    }
    if (use_barrier) {
        pthread_barrier_destroy(&barrier);
    }
    double first = ns_of(started[0]);
    double last = first;

    for (int i = 1; i < THREAD_COUNT; i++) {
        const double t = ns_of(started[i]);

        if (t < first) {
            first = t;
        }
        if (t > last) {
            last = t;
        }
    }
    return (last - first) / NS_PER_US;
}

int main(void)
{
    for (int use_barrier = 0; use_barrier <= 1; use_barrier++) {
        double total = 0.0;

        for (int r = 0; r < ROUNDS; r++) {
            total += run_once(use_barrier);
        }
        printf("%-14s average spread of the four start times: %7.1f microseconds\n",
               use_barrier ? "with barrier:" : "without:", total / ROUNDS);
    }
    return EXIT_SUCCESS;
}
