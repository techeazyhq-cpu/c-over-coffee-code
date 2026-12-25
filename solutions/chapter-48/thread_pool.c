#include <pthread.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "check.h"

#define QUEUE_SLOTS 8
#define WORKER_COUNT 4
#define JOB_COUNT 1000

/* A job is a function pointer and its argument (Chapter 44). */
typedef struct {
    void (*run)(void *argument);
    void *argument;
} job_t;

typedef struct {
    job_t jobs[QUEUE_SLOTS];
    int first;
    int count;
    bool closed;
    pthread_mutex_t lock;
    pthread_cond_t not_full;
    pthread_cond_t not_empty;
} job_queue_t;

static void queue_init(job_queue_t *const queue)
{
    queue->first = 0;
    queue->count = 0;
    queue->closed = false;
    pthread_mutex_init(&queue->lock, NULL);
    pthread_cond_init(&queue->not_full, NULL);
    pthread_cond_init(&queue->not_empty, NULL);
}

static void queue_destroy(job_queue_t *const queue)
{
    pthread_cond_destroy(&queue->not_empty);
    pthread_cond_destroy(&queue->not_full);
    pthread_mutex_destroy(&queue->lock);
}

static void queue_push(job_queue_t *const queue, const job_t job)
{
    pthread_mutex_lock(&queue->lock);
    while (queue->count == QUEUE_SLOTS) {
        pthread_cond_wait(&queue->not_full, &queue->lock);
    }
    queue->jobs[(queue->first + queue->count) % QUEUE_SLOTS] = job;
    queue->count++;
    pthread_cond_signal(&queue->not_empty);
    pthread_mutex_unlock(&queue->lock);
}

static void queue_close(job_queue_t *const queue)
{
    pthread_mutex_lock(&queue->lock);
    queue->closed = true;
    pthread_cond_broadcast(&queue->not_empty);
    pthread_mutex_unlock(&queue->lock);
}

static bool queue_pop(job_queue_t *const queue, job_t *const job)
{
    pthread_mutex_lock(&queue->lock);
    while (queue->count == 0 && !queue->closed) {
        pthread_cond_wait(&queue->not_empty, &queue->lock);
    }
    if (queue->count == 0) {
        pthread_mutex_unlock(&queue->lock);
        return false;
    }
    *job = queue->jobs[queue->first];
    queue->first = (queue->first + 1) % QUEUE_SLOTS;
    queue->count--;
    pthread_cond_signal(&queue->not_full);
    pthread_mutex_unlock(&queue->lock);
    return true;
}

/* Each worker takes jobs until the queue is closed and empty. */
static void *worker(void *const arg)
{
    job_queue_t *const queue = arg;
    job_t job;

    while (queue_pop(queue, &job)) {
        job.run(job.argument);
    }
    return NULL;
}

/* ---- the jobs ---- */
static atomic_long total_of_squares = 0;
static atomic_int jobs_done = 0;

static void square_and_add(void *const argument)
{
    const long number = (long)(intptr_t)argument;

    atomic_fetch_add(&total_of_squares, number * number);
    atomic_fetch_add(&jobs_done, 1);
}

int main(void)
{
    job_queue_t queue;
    pthread_t workers[WORKER_COUNT];

    queue_init(&queue);
    for (int i = 0; i < WORKER_COUNT; i++) {
        check_pthread(pthread_create(&workers[i], NULL, worker, &queue), "create");
    }
    for (long n = 1; n <= JOB_COUNT; n++) {
        queue_push(&queue, (job_t){ .run = square_and_add,
                                    .argument = (void *)(intptr_t)n });
    }
    queue_close(&queue);
    for (int i = 0; i < WORKER_COUNT; i++) {
        check_pthread(pthread_join(workers[i], NULL), "join");
    }
    const long expected = (long)JOB_COUNT * (JOB_COUNT + 1) * (2 * JOB_COUNT + 1) / 6;

    printf("%d jobs done, sum of squares %ld (expected %ld)\n",
           atomic_load(&jobs_done), atomic_load(&total_of_squares), expected);
    queue_destroy(&queue);
    return atomic_load(&total_of_squares) == expected ? EXIT_SUCCESS : EXIT_FAILURE;
}
