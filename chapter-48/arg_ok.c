#include <pthread.h>
#include <stdio.h>
#include "check.h"

#define COOK_COUNT 4

static void *report(void *const arg)
{
    const int cook_number = *(const int *)arg;
    printf("I am cook number %d\n", cook_number);
    return NULL;
}

int main(void)
{
    pthread_t cooks[COOK_COUNT];
    int numbers[COOK_COUNT];            /* one slot per cook, alive until join */

    for (int i = 0; i < COOK_COUNT; i++) {
        numbers[i] = i;
        check_pthread(pthread_create(&cooks[i], NULL, report, &numbers[i]),
                      "pthread_create");
    }
    for (int i = 0; i < COOK_COUNT; i++) {
        check_pthread(pthread_join(cooks[i], NULL), "pthread_join");
    }
    return 0;
}
