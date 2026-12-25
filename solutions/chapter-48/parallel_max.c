#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "check.h"

#define NUMBER_COUNT 50000000ULL
#define THREAD_COUNT 4U

/* A "random" number for position i that does not depend on any shared state
 * (the splitmix64 recipe), so every thread can compute its own numbers, and
 * the check can compute them again in one thread. */
static uint64_t number_at(const uint64_t position)
{
    uint64_t z = position + UINT64_C(0x9E3779B97F4A7C15);

    z = (z ^ (z >> 30)) * UINT64_C(0xBF58476D1CE4E5B9);
    z = (z ^ (z >> 27)) * UINT64_C(0x94D049BB133111EB);
    return z ^ (z >> 31);
}

typedef struct {
    uint64_t first;
    uint64_t last;                      /* one past the end */
    uint64_t biggest;                   /* the thread's private maximum */
} part_t;

static void *find_max(void *const arg)
{
    part_t *const part = arg;
    uint64_t biggest = 0;               /* private: no sharing in the loop */

    for (uint64_t i = part->first; i < part->last; i++) {
        const uint64_t value = number_at(i);

        if (value > biggest) {
            biggest = value;
        }
    }
    part->biggest = biggest;
    return NULL;
}

int main(void)
{
    pthread_t threads[THREAD_COUNT];
    part_t parts[THREAD_COUNT];
    const uint64_t share = NUMBER_COUNT / THREAD_COUNT;

    for (uint64_t t = 0; t < THREAD_COUNT; t++) {
        parts[t] = (part_t){ .first = t * share,
                             .last = (t + 1 == THREAD_COUNT) ? NUMBER_COUNT
                                                             : (t + 1) * share };
        check_pthread(pthread_create(&threads[t], NULL, find_max, &parts[t]),
                      "pthread_create");
    }
    uint64_t biggest = 0;

    for (uint64_t t = 0; t < THREAD_COUNT; t++) {
        check_pthread(pthread_join(threads[t], NULL), "pthread_join");
        if (parts[t].biggest > biggest) {
            biggest = parts[t].biggest;
        }
    }
    part_t whole = { .first = 0, .last = NUMBER_COUNT };

    find_max(&whole);
    printf("biggest of 50 million: %llu\nsingle thread says:    %llu  (%s)\n",
           (unsigned long long)biggest, (unsigned long long)whole.biggest,
           biggest == whole.biggest ? "equal" : "DIFFERENT");
    return biggest == whole.biggest ? EXIT_SUCCESS : EXIT_FAILURE;
}
