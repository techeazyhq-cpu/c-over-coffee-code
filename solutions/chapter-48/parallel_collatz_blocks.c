#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "check.h"

#define LAST_NUMBER 3000000UL
#define MAX_THREADS 8
#define NANOSECONDS_PER_MILLISECOND 1000000.0

typedef struct {
    unsigned long first;                /* this cook starts here ... */
    unsigned long last;                 /* ... and ends here (a block) */
    unsigned long total_steps;          /* the answer for this cook */
} slice_t;

static unsigned long collatz_steps(const unsigned long start)
{
    unsigned long n = start;
    unsigned long steps = 0;

    while (n != 1) {
        n = (n % 2 == 0) ? n / 2 : 3 * n + 1;
        steps++;
    }
    return steps;
}

static void *work_on_slice(void *const arg)
{
    slice_t *const slice = arg;

    unsigned long total = 0;

    for (unsigned long n = slice->first; n <= slice->last; n++) {
        total += collatz_steps(n);
    }
    slice->total_steps = total;
    return NULL;
}

int main(const int argc, char *const argv[])
{
    const int thread_count = (argc == 2) ? atoi(argv[1]) : 1;
    if (thread_count < 1 || thread_count > MAX_THREADS) {
        fprintf(stderr, "usage: %s THREADS (1 to %d)\n", argv[0], MAX_THREADS);
        return EXIT_FAILURE;
    }

    pthread_t threads[MAX_THREADS];
    slice_t slices[MAX_THREADS];
    struct timespec start;
    struct timespec end;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = 0; i < thread_count; i++) {
        const unsigned long block = LAST_NUMBER / (unsigned long)thread_count;
        const unsigned long first = (unsigned long)i * block + 1;
        const unsigned long last = (i == thread_count - 1)
                                       ? LAST_NUMBER
                                       : first + block - 1;
        slices[i] = (slice_t){ .first = first, .last = last };
        check_pthread(pthread_create(&threads[i], NULL, work_on_slice,
                                     &slices[i]), "pthread_create");
    }
    unsigned long grand_total = 0;
    for (int i = 0; i < thread_count; i++) {
        check_pthread(pthread_join(threads[i], NULL), "pthread_join");
        grand_total += slices[i].total_steps;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);

    printf("%d thread(s): total steps %lu, %.0f ms\n", thread_count, grand_total,
           (double)(end.tv_sec - start.tv_sec) * 1000.0
           + (double)(end.tv_nsec - start.tv_nsec) / NANOSECONDS_PER_MILLISECOND);
    return 0;
}
