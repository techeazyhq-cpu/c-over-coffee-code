#include <pthread.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdio.h>
#include <time.h>
#include "check.h"

#ifdef PLAIN_FLAG
static bool closing = false;            /* the Chapter 47 mistake */
#define IS_CLOSING() (closing)
#define SET_CLOSING() (closing = true)
#else
static atomic_bool closing = false;
#define IS_CLOSING() (atomic_load(&closing))
#define SET_CLOSING() (atomic_store(&closing, true))
#endif

static void *serve_until_closing(void *const result)
{
    long cups = 0;

    while (!IS_CLOSING()) {
        cups++;
    }
    *(long *)result = cups;
    return NULL;
}

int main(void)
{
    pthread_t cook;
    long cups_made = 0;

    check_pthread(pthread_create(&cook, NULL, serve_until_closing, &cups_made),
                  "pthread_create");
    nanosleep(&(const struct timespec){ .tv_nsec = 100 * 1000 * 1000 }, NULL);
    SET_CLOSING();                      /* closing time! */
    check_pthread(pthread_join(cook, NULL), "pthread_join");

    puts("the shop is closed");
    return 0;
}
