#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ITEM_COUNT 20000
#define SEED_START 12345u
#define RANDOM_LIMIT 1000000

struct sort_job {
    int *values;
    size_t count;
};

static double seconds_between(const struct timespec start,
                              const struct timespec end)
{
    return (double)(end.tv_sec - start.tv_sec)
           + (double)(end.tv_nsec - start.tv_nsec) / 1e9;
}

static double time_it(void (*const work)(void *context), void *const context)
{
    struct timespec start;
    struct timespec end;

    clock_gettime(CLOCK_MONOTONIC, &start);
    work(context);
    clock_gettime(CLOCK_MONOTONIC, &end);
    return seconds_between(start, end);
}

static int compare_ints(const void *const left, const void *const right)
{
    const int a = *(const int *)left;
    const int b = *(const int *)right;

    return (a > b) - (a < b);
}

static void sort_with_qsort(void *const context)
{
    const struct sort_job *const job = context;

    qsort(job->values, job->count, sizeof job->values[0], compare_ints);
}

static void sort_with_insertion(void *const context)
{
    const struct sort_job *const job = context;

    for (size_t i = 1; i < job->count; i++) {
        const int key = job->values[i];
        size_t j = i;

        while (j > 0 && job->values[j - 1] > key) {
            job->values[j] = job->values[j - 1];
            j--;
        }
        job->values[j] = key;
    }
}

static void fill_random(int values[], const size_t count)
{
    srand(SEED_START);
    for (size_t i = 0; i < count; i++) {
        values[i] = rand() % RANDOM_LIMIT;
    }
}

int main(void)
{
    int *const values = malloc(ITEM_COUNT * sizeof values[0]);

    if (values == NULL) {
        return EXIT_FAILURE;
    }
    struct sort_job job = { values, ITEM_COUNT };

    fill_random(values, ITEM_COUNT);
    printf("qsort:     %.4f s\n", time_it(sort_with_qsort, &job));
    fill_random(values, ITEM_COUNT);
    printf("insertion: %.4f s\n", time_it(sort_with_insertion, &job));
    free(values);
    return EXIT_SUCCESS;
}
