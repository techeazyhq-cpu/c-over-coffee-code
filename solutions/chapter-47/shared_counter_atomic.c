#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>

#define VISITS_PER_THREAD 1000000

static atomic_int visitors = 0;

static void *count_visitors(void *const unused)
{
    (void)unused;
    for (int i = 0; i < VISITS_PER_THREAD; i++) {
        atomic_fetch_add(&visitors, 1);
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

    printf("expected %d, got %d\n", 2 * VISITS_PER_THREAD, atomic_load(&visitors));
    return 0;
}
