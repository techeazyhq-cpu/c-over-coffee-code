#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define BUSY_LOOPS 400000000UL

static double elapsed_seconds(const struct timespec start,
                              const struct timespec end)
{
    return (double)(end.tv_sec - start.tv_sec) +
           (double)(end.tv_nsec - start.tv_nsec) / 1e9;
}

int main(void)
{
    struct timespec wall_start;
    struct timespec wall_end;
    const clock_t cpu_start = clock();

    clock_gettime(CLOCK_MONOTONIC, &wall_start);
    sleep(1);                              /* waiting: the CPU is free */
    volatile unsigned long sink = 0;
    for (unsigned long i = 0; i < BUSY_LOOPS; i++) {
        sink += i;                         /* working: the CPU is busy */
    }
    clock_gettime(CLOCK_MONOTONIC, &wall_end);

    printf("wall clock: %.2f seconds\n", elapsed_seconds(wall_start, wall_end));
    printf("cpu time:   %.2f seconds\n",
           (double)(clock() - cpu_start) / CLOCKS_PER_SEC);
    return EXIT_SUCCESS;
}
