#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include "check.h"

#define ROUNDS 10

typedef enum { TURN_PING, TURN_PONG } turn_t;

static turn_t turn = TURN_PING;
static pthread_mutex_t turn_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t ping_turn = PTHREAD_COND_INITIALIZER;
static pthread_cond_t pong_turn = PTHREAD_COND_INITIALIZER;

static void *ping(void *const unused)
{
    (void)unused;
    for (int i = 0; i < ROUNDS; i++) {
        pthread_mutex_lock(&turn_lock);
        while (turn != TURN_PING) {             /* while, never if */
            pthread_cond_wait(&ping_turn, &turn_lock);
        }
        printf("ping ");
        turn = TURN_PONG;
        pthread_cond_signal(&pong_turn);
        pthread_mutex_unlock(&turn_lock);
    }
    return NULL;
}

static void *pong(void *const unused)
{
    (void)unused;
    for (int i = 0; i < ROUNDS; i++) {
        pthread_mutex_lock(&turn_lock);
        while (turn != TURN_PONG) {
            pthread_cond_wait(&pong_turn, &turn_lock);
        }
        printf("pong ");
        turn = TURN_PING;
        pthread_cond_signal(&ping_turn);
        pthread_mutex_unlock(&turn_lock);
    }
    return NULL;
}

int main(void)
{
    pthread_t ping_thread;
    pthread_t pong_thread;

    /* start pong first: it must wait for its turn, whatever happens */
    check_pthread(pthread_create(&pong_thread, NULL, pong, NULL), "create");
    check_pthread(pthread_create(&ping_thread, NULL, ping, NULL), "create");
    check_pthread(pthread_join(ping_thread, NULL), "join");
    check_pthread(pthread_join(pong_thread, NULL), "join");
    putchar('\n');
    return EXIT_SUCCESS;
}
