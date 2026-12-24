#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "check.h"

#define QUEUE_SLOTS 4
#define ORDER_COUNT 1000
#define BARISTA_COUNT 3

typedef struct {
    int slots[QUEUE_SLOTS];
    int first;                          /* index of the oldest order */
    int count;                          /* how many orders wait */
    bool closed;                        /* no more orders will come */
    pthread_mutex_t lock;
    pthread_cond_t not_full;            /* "there is room again" */
    pthread_cond_t not_empty;           /* "there is an order" or "closed" */
} order_queue_t;

static void queue_init(order_queue_t *const queue)
{
    queue->first = 0;
    queue->count = 0;
    queue->closed = false;
    pthread_mutex_init(&queue->lock, NULL);
    pthread_cond_init(&queue->not_full, NULL);
    pthread_cond_init(&queue->not_empty, NULL);
}

static void queue_destroy(order_queue_t *const queue)
{
    pthread_cond_destroy(&queue->not_empty);
    pthread_cond_destroy(&queue->not_full);
    pthread_mutex_destroy(&queue->lock);
}

static void queue_push(order_queue_t *const queue, const int order_number)
{
    pthread_mutex_lock(&queue->lock);
    while (queue->count == QUEUE_SLOTS) {           /* while, never if */
        pthread_cond_wait(&queue->not_full, &queue->lock);
    }
    queue->slots[(queue->first + queue->count) % QUEUE_SLOTS] = order_number;
    queue->count++;
    pthread_cond_signal(&queue->not_empty);
    pthread_mutex_unlock(&queue->lock);
}

static void queue_close(order_queue_t *const queue)
{
    pthread_mutex_lock(&queue->lock);
    queue->closed = true;
    pthread_cond_broadcast(&queue->not_empty);      /* wake every barista */
    pthread_mutex_unlock(&queue->lock);
}

/* Returns false when the queue is closed and empty. */
static bool queue_pop(order_queue_t *const queue, int *const order_number)
{
    pthread_mutex_lock(&queue->lock);
    while (queue->count == 0 && !queue->closed) {
        pthread_cond_wait(&queue->not_empty, &queue->lock);
    }
    if (queue->count == 0) {
        pthread_mutex_unlock(&queue->lock);
        return false;
    }
    *order_number = queue->slots[queue->first];
    queue->first = (queue->first + 1) % QUEUE_SLOTS;
    queue->count--;
    pthread_cond_signal(&queue->not_full);
    pthread_mutex_unlock(&queue->lock);
    return true;
}

typedef struct {
    order_queue_t *queue;
    int served;                         /* written only by this barista */
    long sum_of_numbers;
} barista_t;

static void *barista_work(void *const arg)
{
    barista_t *const barista = arg;
    int order_number;

    while (queue_pop(barista->queue, &order_number)) {
        barista->served++;
        barista->sum_of_numbers += order_number;
    }
    return NULL;
}

int main(void)
{
    order_queue_t queue;
    barista_t baristas[BARISTA_COUNT];
    pthread_t threads[BARISTA_COUNT];

    queue_init(&queue);
    for (int i = 0; i < BARISTA_COUNT; i++) {
        baristas[i] = (barista_t){ .queue = &queue };
        check_pthread(pthread_create(&threads[i], NULL, barista_work,
                                     &baristas[i]), "pthread_create");
    }
    for (int order = 1; order <= ORDER_COUNT; order++) {
        queue_push(&queue, order);      /* the cashier is the main thread */
    }
    queue_close(&queue);

    int served = 0;
    long sum = 0;
    for (int i = 0; i < BARISTA_COUNT; i++) {
        check_pthread(pthread_join(threads[i], NULL), "pthread_join");
        printf("barista %d served %d orders\n", i, baristas[i].served);
        served += baristas[i].served;
        sum += baristas[i].sum_of_numbers;
    }
    printf("served %d of %d orders, sum of order numbers %ld (expected %d)\n",
           served, ORDER_COUNT, sum, ORDER_COUNT * (ORDER_COUNT + 1) / 2);
    queue_destroy(&queue);
    return 0;
}
