#define _POSIX_C_SOURCE 200809L
#include <pthread.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "check.h"

#define BEAT_NS 100000000L              /* 100 ms between beats */
#define RUN_SECONDS 1                   /* main waits one second ... */
#define RUN_EXTRA_NS 50000000L          /* ... and 50 ms more, between two beats */
#define NS_PER_MS 1000000.0

static atomic_bool stop_requested = false;

static double now_ms(void)
{
    struct timespec t;

    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec * 1000.0 + (double)t.tv_nsec / NS_PER_MS;
}

static void *heartbeat(void *const start_ms)
{
    const double start = *(const double *)start_ms;
    int beats = 0;

    while (!atomic_load(&stop_requested)) {
        nanosleep(&(const struct timespec){ .tv_nsec = BEAT_NS }, NULL);
        printf("heartbeat %d at %.0f ms\n", ++beats, now_ms() - start);
    }
    return NULL;
}

int main(void)
{
    pthread_t thread;
    double start = now_ms();

    check_pthread(pthread_create(&thread, NULL, heartbeat, &start), "create");
    nanosleep(&(const struct timespec){ .tv_sec = RUN_SECONDS,
                                        .tv_nsec = RUN_EXTRA_NS }, NULL);

    const double asked = now_ms();

    atomic_store(&stop_requested, true);
    check_pthread(pthread_join(thread, NULL), "join");
    printf("stopped %.0f ms after the request (at most one beat: 100 ms)\n",
           now_ms() - asked);
    return EXIT_SUCCESS;
}
