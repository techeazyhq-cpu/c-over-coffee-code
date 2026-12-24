#include <pthread.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "check.h"

#define WAIT_SECONDS 1

static atomic_bool spin_ready = false;

static bool cond_ready = false;
static pthread_mutex_t cond_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cond_changed = PTHREAD_COND_INITIALIZER;

static void *spin_waiter(void *const unused)
{
    (void)unused;
    while (!atomic_load(&spin_ready)) {
        /* keep asking: "is it ready yet?" */
    }
    return NULL;
}

static void *sleep_waiter(void *const unused)
{
    (void)unused;
    pthread_mutex_lock(&cond_lock);
    while (!cond_ready) {
        pthread_cond_wait(&cond_changed, &cond_lock);
    }
    pthread_mutex_unlock(&cond_lock);
    return NULL;
}

int main(const int argc, char *const argv[])
{
    const bool use_spin = (argc == 2 && strcmp(argv[1], "spin") == 0);
    pthread_t waiter;

    check_pthread(pthread_create(&waiter, NULL,
                                 use_spin ? spin_waiter : sleep_waiter, NULL),
                  "pthread_create");

    nanosleep(&(const struct timespec){ .tv_sec = WAIT_SECONDS }, NULL);

    if (use_spin) {
        atomic_store(&spin_ready, true);
    } else {
        pthread_mutex_lock(&cond_lock);
        cond_ready = true;
        pthread_cond_signal(&cond_changed);
        pthread_mutex_unlock(&cond_lock);
    }
    check_pthread(pthread_join(waiter, NULL), "pthread_join");

    printf("%-5s: waited %d s, CPU time used by the process: %.2f s\n",
           use_spin ? "spin" : "sleep", WAIT_SECONDS,
           (double)clock() / CLOCKS_PER_SEC);
    return 0;
}
