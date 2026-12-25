#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <time.h>
#include "check.h"

#define QUEUE_SLOTS 4
#define ORDER_COUNT 1000
#define BARISTA_COUNT 3

typedef enum {
    POP_OK,             /* an order was taken */
    POP_EMPTY,          /* try_pop: nothing there now (not closed) */
    POP_TIMEOUT,        /* pop_timed: time ran out, queue still open */
    POP_CLOSED          /* closed and empty: no more orders ever */
} pop_result_t;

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

/* Returns at once. POP_EMPTY means "try again later", POP_CLOSED means "stop". */
static pop_result_t queue_try_pop(order_queue_t *const queue,
                                  int *const order_number)
{
    pthread_mutex_lock(&queue->lock);
    pop_result_t result = POP_OK;

    if (queue->count == 0) {
        result = queue->closed ? POP_CLOSED : POP_EMPTY;
    } else {
        *order_number = queue->slots[queue->first];
        queue->first = (queue->first + 1) % QUEUE_SLOTS;
        queue->count--;
        pthread_cond_signal(&queue->not_full);
    }
    pthread_mutex_unlock(&queue->lock);
    return result;
}

/* Waits at most `milliseconds`. The deadline is an absolute time on
 * CLOCK_REALTIME, which is the clock a condition variable uses by default. */
static pop_result_t queue_pop_timed(order_queue_t *const queue,
                                    int *const order_number,
                                    const long milliseconds)
{
    struct timespec deadline;

    clock_gettime(CLOCK_REALTIME, &deadline);
    deadline.tv_sec += milliseconds / 1000;
    deadline.tv_nsec += (milliseconds % 1000) * 1000000L;
    if (deadline.tv_nsec >= 1000000000L) {
        deadline.tv_sec++;
        deadline.tv_nsec -= 1000000000L;
    }
    pthread_mutex_lock(&queue->lock);
    while (queue->count == 0 && !queue->closed) {
        const int error = pthread_cond_timedwait(&queue->not_empty,
                                                 &queue->lock, &deadline);
        if (error == ETIMEDOUT) {
            break;                      /* the lock is held again here */
        }
    }
    pop_result_t result = POP_OK;

    if (queue->count == 0) {
        result = queue->closed ? POP_CLOSED : POP_TIMEOUT;
    } else {
        *order_number = queue->slots[queue->first];
        queue->first = (queue->first + 1) % QUEUE_SLOTS;
        queue->count--;
        pthread_cond_signal(&queue->not_full);
    }
    pthread_mutex_unlock(&queue->lock);
    return result;
}

typedef struct {
    order_queue_t *queue;
    int served;                         /* written only by this barista */
    long sum_of_numbers;
} barista_t;

static const char *name_of(const pop_result_t result)
{
    static const char *const names[] = { "POP_OK", "POP_EMPTY", "POP_TIMEOUT",
                                         "POP_CLOSED" };
    return names[result];
}

static void *late_cashier(void *const arg)
{
    order_queue_t *const queue = arg;

    nanosleep(&(const struct timespec){ .tv_nsec = 300 * 1000 * 1000 }, NULL);
    queue_push(queue, 42);
    return NULL;
}

int main(void)
{
    order_queue_t queue;
    int order = 0;
    pop_result_t result;

    queue_init(&queue);
    result = queue_try_pop(&queue, &order);
    printf("try_pop on an empty open queue : %s\n", name_of(result));
    queue_push(&queue, 7);
    result = queue_try_pop(&queue, &order);
    printf("try_pop after one push         : %s (order %d)\n", name_of(result), order);

    result = queue_pop_timed(&queue, &order, 100);
    printf("pop_timed 100 ms, nobody comes : %s\n", name_of(result));

    pthread_t cashier;
    check_pthread(pthread_create(&cashier, NULL, late_cashier, &queue), "create");
    result = queue_pop_timed(&queue, &order, 2000);
    printf("pop_timed 2000 ms, order at 300: %s (order %d)\n", name_of(result), order);
    check_pthread(pthread_join(cashier, NULL), "join");

    queue_close(&queue);
    result = queue_try_pop(&queue, &order);
    printf("try_pop after close            : %s\n", name_of(result));
    result = queue_pop_timed(&queue, &order, 100);
    printf("pop_timed after close          : %s\n", name_of(result));
    queue_destroy(&queue);
    return 0;
}
