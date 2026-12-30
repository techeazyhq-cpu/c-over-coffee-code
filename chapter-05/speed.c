#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define COUNT 100000000UL

static double now(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec / 1e9;
}

int main(void)
{
    uint8_t  *small = malloc(COUNT * sizeof(uint8_t));
    uint64_t *big   = malloc(COUNT * sizeof(uint64_t));
    if (!small || !big) {
        return 1;
    }

    for (size_t i = 0; i < COUNT; i++) {
        small[i] = (uint8_t)(i % 100);
        big[i]   = i % 100;
    }

    double t0 = now();
    uint64_t sum1 = 0;
    for (size_t i = 0; i < COUNT; i++) sum1 += small[i];
    double t1 = now();
    uint64_t sum2 = 0;
    for (size_t i = 0; i < COUNT; i++) sum2 += big[i];
    double t2 = now();

    printf("uint8_t  array: %4zu MB, sum %lu, %.3f s\n",
           COUNT * sizeof(uint8_t) / 1000000, (unsigned long)sum1, t1 - t0);
    printf("uint64_t array: %4zu MB, sum %lu, %.3f s\n",
           COUNT * sizeof(uint64_t) / 1000000, (unsigned long)sum2, t2 - t1);
    free(small);
    free(big);
    return 0;
}
