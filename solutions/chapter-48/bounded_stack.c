#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "check.h"

#define STACK_SLOTS 8
#define ITEMS_PER_PRODUCER 50000
#define PRODUCER_COUNT 2
#define CONSUMER_COUNT 3

/* A last-in, first-out stack that waits: push waits while it is full, pop
 * waits while it is empty (and not closed). Same plan as order_queue.c. */
typedef struct {
    int items[STACK_SLOTS];
    int count;                          /* items[count - 1] is the top */
    bool closed;
    pthread_mutex_t lock;
    pthread_cond_t not_full;
    pthread_cond_t not_empty;
} bounded_stack_t;

static void stack_init(bounded_stack_t *const stack)
{
    stack->count = 0;
    stack->closed = false;
    pthread_mutex_init(&stack->lock, NULL);
    pthread_cond_init(&stack->not_full, NULL);
    pthread_cond_init(&stack->not_empty, NULL);
}

static void stack_destroy(bounded_stack_t *const stack)
{
    pthread_cond_destroy(&stack->not_empty);
    pthread_cond_destroy(&stack->not_full);
    pthread_mutex_destroy(&stack->lock);
}

static void stack_push(bounded_stack_t *const stack, const int item)
{
    pthread_mutex_lock(&stack->lock);
    while (stack->count == STACK_SLOTS) {
        pthread_cond_wait(&stack->not_full, &stack->lock);
    }
    stack->items[stack->count++] = item;
    pthread_cond_signal(&stack->not_empty);
    pthread_mutex_unlock(&stack->lock);
}

static void stack_close(bounded_stack_t *const stack)
{
    pthread_mutex_lock(&stack->lock);
    stack->closed = true;
    pthread_cond_broadcast(&stack->not_empty);      /* wake every consumer */
    pthread_mutex_unlock(&stack->lock);
}

/* Returns false when the stack is closed and empty. */
static bool stack_pop(bounded_stack_t *const stack, int *const item)
{
    pthread_mutex_lock(&stack->lock);
    while (stack->count == 0 && !stack->closed) {
        pthread_cond_wait(&stack->not_empty, &stack->lock);
    }
    if (stack->count == 0) {
        pthread_mutex_unlock(&stack->lock);
        return false;
    }
    *item = stack->items[--stack->count];
    pthread_cond_signal(&stack->not_full);
    pthread_mutex_unlock(&stack->lock);
    return true;
}

typedef struct {
    bounded_stack_t *stack;
    long sum;
    int taken;
} worker_t;

static void *produce(void *const arg)
{
    worker_t *const worker = arg;

    for (int i = 1; i <= ITEMS_PER_PRODUCER; i++) {
        stack_push(worker->stack, i);
    }
    return NULL;
}

static void *consume(void *const arg)
{
    worker_t *const worker = arg;
    int item = 0;

    while (stack_pop(worker->stack, &item)) {
        worker->sum += item;
        worker->taken++;
    }
    return NULL;
}

int main(void)
{
    bounded_stack_t stack;
    worker_t producers[PRODUCER_COUNT];
    worker_t consumers[CONSUMER_COUNT];
    pthread_t producer_threads[PRODUCER_COUNT];
    pthread_t consumer_threads[CONSUMER_COUNT];

    stack_init(&stack);
    /* single-thread check of the LIFO order first */
    for (int i = 1; i <= 3; i++) {
        stack_push(&stack, i * 10);
    }
    int top = 0;

    stack_pop(&stack, &top);
    printf("pushed 10 20 30, first pop gives %d (last in, first out)\n", top);
    stack_pop(&stack, &top);
    stack_pop(&stack, &top);

    for (int i = 0; i < CONSUMER_COUNT; i++) {
        consumers[i] = (worker_t){ .stack = &stack };
        check_pthread(pthread_create(&consumer_threads[i], NULL, consume,
                                     &consumers[i]), "create");
    }
    for (int i = 0; i < PRODUCER_COUNT; i++) {
        producers[i] = (worker_t){ .stack = &stack };
        check_pthread(pthread_create(&producer_threads[i], NULL, produce,
                                     &producers[i]), "create");
    }
    for (int i = 0; i < PRODUCER_COUNT; i++) {
        check_pthread(pthread_join(producer_threads[i], NULL), "join");
    }
    stack_close(&stack);
    long sum = 0;
    int taken = 0;

    for (int i = 0; i < CONSUMER_COUNT; i++) {
        check_pthread(pthread_join(consumer_threads[i], NULL), "join");
        sum += consumers[i].sum;
        taken += consumers[i].taken;
    }
    const long expected = (long)PRODUCER_COUNT * ITEMS_PER_PRODUCER
                          * (ITEMS_PER_PRODUCER + 1) / 2;

    printf("taken %d of %d items, sum %ld (expected %ld)\n", taken,
           PRODUCER_COUNT * ITEMS_PER_PRODUCER, sum, expected);
    stack_destroy(&stack);
    return sum == expected ? EXIT_SUCCESS : EXIT_FAILURE;
}
