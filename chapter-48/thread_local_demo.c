#include <errno.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include "check.h"

#define COOK_COUNT 3

static atomic_int shared_cups = 0;      /* one counter for the whole shop */
static _Thread_local int my_cups = 0;   /* one counter per thread */

static void *make_cups(void *const arg)
{
    const int cook_number = *(const int *)arg;
    const int cups_to_make = 1000 * (cook_number + 1);

    for (int i = 0; i < cups_to_make; i++) {
        my_cups++;
        atomic_fetch_add(&shared_cups, 1);
    }
    errno = cook_number + 100;          /* errno is per thread too */
    printf("cook %d: my_cups = %d, errno = %d\n", cook_number, my_cups, errno);
    return NULL;
}

int main(void)
{
    pthread_t cooks[COOK_COUNT];
    int numbers[COOK_COUNT];

    errno = 5;
    for (int i = 0; i < COOK_COUNT; i++) {
        numbers[i] = i;
        check_pthread(pthread_create(&cooks[i], NULL, make_cups, &numbers[i]),
                      "pthread_create");
    }
    for (int i = 0; i < COOK_COUNT; i++) {
        check_pthread(pthread_join(cooks[i], NULL), "pthread_join");
    }
    printf("main: my_cups = %d, errno = %d, shared_cups = %d\n",
           my_cups, errno, atomic_load(&shared_cups));
    return 0;
}
