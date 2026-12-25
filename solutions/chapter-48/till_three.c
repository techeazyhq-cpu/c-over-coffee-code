#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include "check.h"

#define TILL_COUNT 3
#define THREAD_COUNT 4
#define START_CENTS 100000L
#define TRANSFERS_PER_THREAD 100000

typedef struct {
    pthread_mutex_t lock;
    long cents;
} till_t;

static till_t tills[TILL_COUNT];

/* The lock order rule: ALWAYS lock the till with the smaller number first.
 * Then no two threads can wait for each other in a circle. */
static void move_cents(const int from, const int to, const long cents)
{
    const int first = from < to ? from : to;
    const int second = from < to ? to : from;

    pthread_mutex_lock(&tills[first].lock);
    pthread_mutex_lock(&tills[second].lock);
    tills[from].cents -= cents;
    tills[to].cents += cents;
    pthread_mutex_unlock(&tills[second].lock);
    pthread_mutex_unlock(&tills[first].lock);
}

static void *shuffle_money(void *const arg)
{
    unsigned int seed = *(const unsigned int *)arg;

    for (int i = 0; i < TRANSFERS_PER_THREAD; i++) {
        const int from = rand_r(&seed) % TILL_COUNT;
        const int to = (from + 1 + rand_r(&seed) % (TILL_COUNT - 1)) % TILL_COUNT;

        move_cents(from, to, 1 + rand_r(&seed) % 5);
    }
    return NULL;
}

int main(void)
{
    pthread_t threads[THREAD_COUNT];
    unsigned int seeds[THREAD_COUNT];

    for (int i = 0; i < TILL_COUNT; i++) {
        pthread_mutex_init(&tills[i].lock, NULL);
        tills[i].cents = START_CENTS;
    }
    for (int i = 0; i < THREAD_COUNT; i++) {
        seeds[i] = 100u + (unsigned int)i;
        check_pthread(pthread_create(&threads[i], NULL, shuffle_money, &seeds[i]),
                      "pthread_create");
    }
    for (int i = 0; i < THREAD_COUNT; i++) {
        check_pthread(pthread_join(threads[i], NULL), "pthread_join");
    }
    long total = 0;

    for (int i = 0; i < TILL_COUNT; i++) {
        printf("till %d: %ld\n", i, tills[i].cents);
        total += tills[i].cents;
        pthread_mutex_destroy(&tills[i].lock);
    }
    printf("total %ld (should be %ld)\n", total, TILL_COUNT * START_CENTS);
    return total == TILL_COUNT * START_CENTS ? EXIT_SUCCESS : EXIT_FAILURE;
}
