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
    int number;

    for (number = 0; number < COOK_COUNT; number++) {
        check_pthread(pthread_create(&cooks[number], NULL, report, &number),
                      "pthread_create");
    }
    for (int i = 0; i < COOK_COUNT; i++) {
        check_pthread(pthread_join(cooks[i], NULL), "pthread_join");
    }
    return 0;
}
