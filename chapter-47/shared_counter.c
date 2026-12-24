#include <pthread.h>
#include <stdio.h>

#define VISITS_PER_THREAD 1000000

static volatile int visitors = 0;       /* volatile, but NOT atomic */

static void *count_visitors(void *const unused)
{
    (void)unused;
    for (int i = 0; i < VISITS_PER_THREAD; i++) {
        visitors++;
    }
    return NULL;
}

int main(void)
{
    pthread_t door_a;
    pthread_t door_b;

    pthread_create(&door_a, NULL, count_visitors, NULL);
    pthread_create(&door_b, NULL, count_visitors, NULL);
    pthread_join(door_a, NULL);
    pthread_join(door_b, NULL);

    printf("expected %d, got %d\n", 2 * VISITS_PER_THREAD, visitors);
    return 0;
}
