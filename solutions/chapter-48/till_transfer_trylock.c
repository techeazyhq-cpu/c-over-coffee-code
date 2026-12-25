#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "check.h"

#define TILL_COUNT 2
#define START_CENTS 100000
#define TRANSFERS_PER_THREAD 200000
#define TRANSFER_CENTS 1

typedef enum { STYLE_NO_LOCKS, STYLE_NAIVE, STYLE_ORDERED } style_t;

typedef struct {
    pthread_mutex_t lock;
    long cents;
} till_t;

static till_t tills[TILL_COUNT];
static style_t style = STYLE_NO_LOCKS;

static void move_cents(const int from, const int to)
{
    if (style == STYLE_NO_LOCKS) {
        tills[from].cents -= TRANSFER_CENTS;
        tills[to].cents += TRANSFER_CENTS;
        return;
    }
    /* naive: lock the till we take from first, then the one we give to */
    /* ordered: always lock the till with the smaller number first */
    const int first = (style == STYLE_ORDERED && to < from) ? to : from;
    const int second = (first == from) ? to : from;

    if (style == STYLE_NAIVE) {
        for (;;) {
            if (pthread_mutex_trylock(&tills[first].lock) != 0) {
                continue;                       /* busy: try again */
            }
            if (pthread_mutex_trylock(&tills[second].lock) == 0) {
                break;                          /* got both */
            }
            pthread_mutex_unlock(&tills[first].lock);   /* give back, retry */
        }
    } else {
        pthread_mutex_lock(&tills[first].lock);
        pthread_mutex_lock(&tills[second].lock);
    }
    tills[from].cents -= TRANSFER_CENTS;
    tills[to].cents += TRANSFER_CENTS;
    pthread_mutex_unlock(&tills[second].lock);
    pthread_mutex_unlock(&tills[first].lock);
}

static void *shuffle_money(void *const arg)
{
    const int from = *(const int *)arg;
    const int to = 1 - from;

    for (int i = 0; i < TRANSFERS_PER_THREAD; i++) {
        move_cents(from, to);
    }
    return NULL;
}

int main(const int argc, char *const argv[])
{
    if (argc == 2 && strcmp(argv[1], "naive") == 0) {
        style = STYLE_NAIVE;
    } else if (argc == 2 && strcmp(argv[1], "ordered") == 0) {
        style = STYLE_ORDERED;
    }
    for (int i = 0; i < TILL_COUNT; i++) {
        pthread_mutex_init(&tills[i].lock, NULL);
        tills[i].cents = START_CENTS;
    }

    int direction[TILL_COUNT] = { 0, 1 };        /* one thread each way */
    pthread_t threads[TILL_COUNT];
    for (int i = 0; i < TILL_COUNT; i++) {
        check_pthread(pthread_create(&threads[i], NULL, shuffle_money,
                                     &direction[i]), "pthread_create");
    }
    for (int i = 0; i < TILL_COUNT; i++) {
        check_pthread(pthread_join(threads[i], NULL), "pthread_join");
    }

    for (int i = 0; i < TILL_COUNT; i++) {
        pthread_mutex_destroy(&tills[i].lock);
    }
    printf("till 0: %ld, till 1: %ld, total: %ld (should be %d)\n",
           tills[0].cents, tills[1].cents,
           tills[0].cents + tills[1].cents, TILL_COUNT * START_CENTS);
    return 0;
}
