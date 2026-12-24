#include <pthread.h>
#include <stdio.h>
#include <time.h>
#include "check.h"

#define VISITS_PER_THREAD 1000
#define LUNCH_BREAK_NS 50000            /* 50 microseconds between the steps */

static int visitors = 0;

static void *count_slowly(void *const unused)
{
    (void)unused;
    for (int i = 0; i < VISITS_PER_THREAD; i++) {
        const int copy = visitors;                         /* step 1: load */
        nanosleep(&(const struct timespec){ .tv_nsec = LUNCH_BREAK_NS }, NULL);
        visitors = copy + 1;                               /* step 2: store */
    }
    return NULL;
}

int main(void)
{
    pthread_t door_a;
    pthread_t door_b;

    check_pthread(pthread_create(&door_a, NULL, count_slowly, NULL), "create");
    check_pthread(pthread_create(&door_b, NULL, count_slowly, NULL), "create");
    check_pthread(pthread_join(door_a, NULL), "join");
    check_pthread(pthread_join(door_b, NULL), "join");

    printf("expected %d, got %d\n", 2 * VISITS_PER_THREAD, visitors);
    return 0;
}
