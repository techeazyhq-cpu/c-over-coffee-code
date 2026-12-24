#include <pthread.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "check.h"

#define MAX_THREADS 8
#define ORDERS_PER_THREAD 5000000
#define NANOSECONDS_PER_MILLISECOND 1000000.0

typedef enum { TALLY_MUTEX, TALLY_ATOMIC, TALLY_LOCAL } tally_style_t;

typedef struct {
    tally_style_t style;
    unsigned int seed;
} job_t;

static long shared_hits = 0;
static pthread_mutex_t shared_hits_lock = PTHREAD_MUTEX_INITIALIZER;
static atomic_long atomic_hits = 0;

/* A tiny random number recipe; about half of the orders want oat milk. */
static bool wants_oat_milk(unsigned int *const state)
{
    *state = *state * 1103515245u + 12345u;
    return ((*state >> 16) & 1u) != 0;
}

static void *serve_orders(void *const arg)
{
    const job_t *const job = arg;
    unsigned int state = job->seed;
    long my_hits = 0;

    for (int i = 0; i < ORDERS_PER_THREAD; i++) {
        if (!wants_oat_milk(&state)) {
            continue;
        }
        if (job->style == TALLY_MUTEX) {
            pthread_mutex_lock(&shared_hits_lock);
            shared_hits++;
            pthread_mutex_unlock(&shared_hits_lock);
        } else if (job->style == TALLY_ATOMIC) {
            atomic_fetch_add(&atomic_hits, 1);
        } else {
            my_hits++;                  /* private: no one else can see it */
        }
    }
    if (job->style == TALLY_LOCAL) {
        atomic_fetch_add(&atomic_hits, my_hits);  /* share once, at the end */
    }
    return NULL;
}

static double elapsed_ms(const struct timespec start, const struct timespec end)
{
    return (double)(end.tv_sec - start.tv_sec) * 1000.0
         + (double)(end.tv_nsec - start.tv_nsec) / NANOSECONDS_PER_MILLISECOND;
}

int main(const int argc, char *const argv[])
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s mutex|atomic|local THREADS\n", argv[0]);
        return EXIT_FAILURE;
    }
    const int thread_count = atoi(argv[2]);
    tally_style_t style = TALLY_LOCAL;
    if (strcmp(argv[1], "mutex") == 0) {
        style = TALLY_MUTEX;
    } else if (strcmp(argv[1], "atomic") == 0) {
        style = TALLY_ATOMIC;
    }
    if (thread_count < 1 || thread_count > MAX_THREADS) {
        fprintf(stderr, "THREADS must be 1 to %d\n", MAX_THREADS);
        return EXIT_FAILURE;
    }

    pthread_t threads[MAX_THREADS];
    job_t jobs[MAX_THREADS];
    struct timespec start;
    struct timespec end;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = 0; i < thread_count; i++) {
        jobs[i] = (job_t){ .style = style, .seed = (unsigned int)i + 1u };
        check_pthread(pthread_create(&threads[i], NULL, serve_orders, &jobs[i]),
                      "pthread_create");
    }
    for (int i = 0; i < thread_count; i++) {
        check_pthread(pthread_join(threads[i], NULL), "pthread_join");
    }
    clock_gettime(CLOCK_MONOTONIC, &end);

    const long total = (style == TALLY_MUTEX) ? shared_hits
                                              : atomic_load(&atomic_hits);
    printf("%-6s %d thread(s): %ld oat milk orders, %.0f ms\n",
           argv[1], thread_count, total, elapsed_ms(start, end));
    return 0;
}
