/* Exercise 48: run a function and print its CPU time and its wall time. */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define SORT_ITEMS 2000000
#define NANOSECONDS_PER_SECOND 1e9

typedef void (*job_t)(void);

static double seconds_between(const struct timespec start, const struct timespec end)
{
    return (double)(end.tv_sec - start.tv_sec)
           + (double)(end.tv_nsec - start.tv_nsec) / NANOSECONDS_PER_SECOND;
}

static void run_timed(const char name[], const job_t job)
{
    struct timespec wall_start;
    struct timespec wall_end;
    const clock_t cpu_start = clock();

    clock_gettime(CLOCK_MONOTONIC, &wall_start);
    job();
    clock_gettime(CLOCK_MONOTONIC, &wall_end);

    const double cpu_seconds = (double)(clock() - cpu_start) / CLOCKS_PER_SEC;

    printf("%-12s cpu %.3f s   wall %.3f s\n", name, cpu_seconds,
           seconds_between(wall_start, wall_end));
}

static int compare_ints(const void *const first, const void *const second)
{
    const int left = *(const int *)first;
    const int right = *(const int *)second;

    return (left > right) - (left < right);
}

static void sort_job(void)
{
    int *const values = malloc(SORT_ITEMS * sizeof *values);

    if (values == NULL) {
        return;
    }
    srand(1);
    for (size_t i = 0; i < SORT_ITEMS; i++) {
        values[i] = rand();
    }
    qsort(values, SORT_ITEMS, sizeof values[0], compare_ints);
    free(values);
}

static void sleep_job(void)
{
    sleep(1);
}

int main(void)
{
    run_timed("qsort 2M", sort_job);
    run_timed("sleep(1)", sleep_job);
    return EXIT_SUCCESS;
}
