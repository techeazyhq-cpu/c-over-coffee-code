#include <pthread.h>
#include <stdalign.h>
#include <stdatomic.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "check.h"

#define THREAD_COUNT 4
#define CACHE_LINE_BYTES 64
#define BUMPS_PER_THREAD 20000000
#define NANOSECONDS_PER_MILLISECOND 1000000.0

typedef struct {
    atomic_long value;
} close_slot_t;                         /* 8 bytes: neighbours share a line */

typedef struct {
    alignas(CACHE_LINE_BYTES) atomic_long value;
} apart_slot_t;                         /* padded: one slot per line */

static close_slot_t close_slots[THREAD_COUNT];
static apart_slot_t apart_slots[THREAD_COUNT];

static void *bump_close(void *const arg)
{
    atomic_long *const mine = &close_slots[*(const int *)arg].value;
    for (long i = 0; i < BUMPS_PER_THREAD; i++) {
        atomic_fetch_add_explicit(mine, 1, memory_order_relaxed);
    }
    return NULL;
}

static void *bump_apart(void *const arg)
{
    atomic_long *const mine = &apart_slots[*(const int *)arg].value;
    for (long i = 0; i < BUMPS_PER_THREAD; i++) {
        atomic_fetch_add_explicit(mine, 1, memory_order_relaxed);
    }
    return NULL;
}

static double run(void *(*const body)(void *))
{
    pthread_t threads[THREAD_COUNT];
    int numbers[THREAD_COUNT];
    struct timespec start;
    struct timespec end;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = 0; i < THREAD_COUNT; i++) {
        numbers[i] = i;
        check_pthread(pthread_create(&threads[i], NULL, body, &numbers[i]),
                      "pthread_create");
    }
    for (int i = 0; i < THREAD_COUNT; i++) {
        check_pthread(pthread_join(threads[i], NULL), "pthread_join");
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    return (double)(end.tv_sec - start.tv_sec) * 1000.0
         + (double)(end.tv_nsec - start.tv_nsec) / NANOSECONDS_PER_MILLISECOND;
}

int main(void)
{
    printf("sizeof close_slot_t = %zu, sizeof apart_slot_t = %zu\n",
           sizeof(close_slot_t), sizeof(apart_slot_t));
    printf("neighbours in one cache line: %6.0f ms\n", run(bump_close));
    printf("one slot per cache line:      %6.0f ms\n", run(bump_apart));
    return 0;
}
