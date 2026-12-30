#include <pthread.h>
#include <stdio.h>
#include "check.h"

#define VISITS_PER_THREAD 1000000

static int visitors = 0;
static pthread_mutex_t visitors_lock = PTHREAD_MUTEX_INITIALIZER;

static void *count_visitors(void *const unused)
{
    (void)unused;
    for (int i = 0; i < VISITS_PER_THREAD; i++) {
        pthread_mutex_lock(&visitors_lock);
        visitors++;                     /* only one thread at a time is here */
        pthread_mutex_unlock(&visitors_lock);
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

    printf("expected %d, got %d\n", 2 * VISITS_PER_THREAD, visitors);
    return 0;
}
