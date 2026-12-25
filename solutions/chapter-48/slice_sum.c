#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include "check.h"

#define NUMBER_COUNT 10000000UL
#define THREAD_COUNT 4U

typedef struct {
    const int *numbers;                 /* the whole array (only read) */
    size_t first;                       /* this thread's slice: [first, last) */
    size_t last;
    long long sum;                      /* the answer for this slice */
} slice_t;

static void *sum_slice(void *const arg)
{
    slice_t *const slice = arg;
    long long total = 0;                /* private: no sharing while working */

    for (size_t i = slice->first; i < slice->last; i++) {
        total += slice->numbers[i];
    }
    slice->sum = total;                 /* one write at the end */
    return NULL;
}

int main(void)
{
    int *const numbers = malloc(NUMBER_COUNT * sizeof numbers[0]);

    if (numbers == NULL) {
        return EXIT_FAILURE;
    }
    for (size_t i = 0; i < NUMBER_COUNT; i++) {
        numbers[i] = (int)(i % 1000) - 400;
    }

    pthread_t threads[THREAD_COUNT];
    slice_t slices[THREAD_COUNT];
    const size_t share = NUMBER_COUNT / THREAD_COUNT;

    for (size_t t = 0; t < THREAD_COUNT; t++) {
        slices[t] = (slice_t){ .numbers = numbers, .first = t * share,
                               .last = (t == THREAD_COUNT - 1)
                                           ? NUMBER_COUNT : (t + 1) * share };
        check_pthread(pthread_create(&threads[t], NULL, sum_slice, &slices[t]),
                      "pthread_create");
    }
    long long merged = 0;

    for (size_t t = 0; t < THREAD_COUNT; t++) {
        check_pthread(pthread_join(threads[t], NULL), "pthread_join");
        merged += slices[t].sum;        /* safe: the thread has finished */
    }
    long long plain = 0;

    for (size_t i = 0; i < NUMBER_COUNT; i++) {
        plain += numbers[i];
    }
    printf("merged sum %lld, plain loop %lld: %s\n", merged, plain,
           merged == plain ? "equal" : "DIFFERENT");
    free(numbers);
    return merged == plain ? EXIT_SUCCESS : EXIT_FAILURE;
}
