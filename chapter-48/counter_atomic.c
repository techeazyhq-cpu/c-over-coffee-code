#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include "check.h"

#define VISITS_PER_THREAD 1000000

static atomic_int visitors = 0;

static void *count_visitors(void *const unused)
{
    (void)unused;
    for (int i = 0; i < VISITS_PER_THREAD; i++) {
        atomic_fetch_add(&visitors, 1); /* one indivisible step */
    }
    return NULL;
}

int main(void)
{
    pthread_t door_a;
    pthread_t door_b;

    check_pthread(pthread_create(&door_a, NULL, count_visitors, NULL),
                  "create");
    check_pthread(pthread_create(&door_b, NULL, count_visitors, NULL),
                  "create");
    check_pthread(pthread_join(door_a, NULL), "join");
    check_pthread(pthread_join(door_b, NULL), "join");

    printf("expected %d, got %d\n", 2 * VISITS_PER_THREAD,
           atomic_load(&visitors));
    return 0;
}
