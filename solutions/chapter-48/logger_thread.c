#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "check.h"

#define LINE_SIZE 80
#define LOG_SLOTS 16
#define WORKER_COUNT 4
#define LINES_PER_WORKER 5

/* A queue of text lines. Many threads send; ONE thread (the logger) prints. */
typedef struct {
    char lines[LOG_SLOTS][LINE_SIZE];
    int first;
    int count;
    bool closed;
    pthread_mutex_t lock;
    pthread_cond_t not_full;
    pthread_cond_t not_empty;
} log_queue_t;

static log_queue_t queue = {
    .lock = PTHREAD_MUTEX_INITIALIZER,
    .not_full = PTHREAD_COND_INITIALIZER,
    .not_empty = PTHREAD_COND_INITIALIZER,
};

static void log_send(const char line[])
{
    pthread_mutex_lock(&queue.lock);
    while (queue.count == LOG_SLOTS) {
        pthread_cond_wait(&queue.not_full, &queue.lock);
    }
    snprintf(queue.lines[(queue.first + queue.count) % LOG_SLOTS], LINE_SIZE,
             "%s", line);
    queue.count++;
    pthread_cond_signal(&queue.not_empty);
    pthread_mutex_unlock(&queue.lock);
}

/* Copies one line into `line`. Returns false when closed and empty. */
static bool log_take(char line[LINE_SIZE])
{
    pthread_mutex_lock(&queue.lock);
    while (queue.count == 0 && !queue.closed) {
        pthread_cond_wait(&queue.not_empty, &queue.lock);
    }
    if (queue.count == 0) {
        pthread_mutex_unlock(&queue.lock);
        return false;
    }
    snprintf(line, LINE_SIZE, "%s", queue.lines[queue.first]);
    queue.first = (queue.first + 1) % LOG_SLOTS;
    queue.count--;
    pthread_cond_signal(&queue.not_full);
    pthread_mutex_unlock(&queue.lock);
    return true;
}

static void *logger(void *const arg)
{
    int *const printed = arg;
    char line[LINE_SIZE];

    while (log_take(line)) {
        printf("%s\n", line);           /* the ONLY printf in the program */
        (*printed)++;
    }
    return NULL;
}

static void *worker(void *const arg)
{
    const int number = *(const int *)arg;
    char line[LINE_SIZE];

    for (int i = 1; i <= LINES_PER_WORKER; i++) {
        snprintf(line, sizeof line, "worker %d: step %d of %d", number, i,
                 LINES_PER_WORKER);
        log_send(line);
    }
    return NULL;
}

int main(void)
{
    pthread_t logger_thread;
    pthread_t workers[WORKER_COUNT];
    int numbers[WORKER_COUNT];
    int printed = 0;

    check_pthread(pthread_create(&logger_thread, NULL, logger, &printed), "create");
    for (int i = 0; i < WORKER_COUNT; i++) {
        numbers[i] = i + 1;
        check_pthread(pthread_create(&workers[i], NULL, worker, &numbers[i]),
                      "create");
    }
    for (int i = 0; i < WORKER_COUNT; i++) {
        check_pthread(pthread_join(workers[i], NULL), "join");
    }
    pthread_mutex_lock(&queue.lock);
    queue.closed = true;
    pthread_cond_broadcast(&queue.not_empty);
    pthread_mutex_unlock(&queue.lock);
    check_pthread(pthread_join(logger_thread, NULL), "join");

    printf("logger printed %d lines (expected %d)\n", printed,
           WORKER_COUNT * LINES_PER_WORKER);
    return printed == WORKER_COUNT * LINES_PER_WORKER ? EXIT_SUCCESS : EXIT_FAILURE;
}
