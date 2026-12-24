#include <pthread.h>
#include <stdio.h>
#include "check.h"

static void *greet(void *const name)
{
    printf("Hello from the %s cook\n", (const char *)name);
    return NULL;
}

int main(void)
{
    pthread_t left_cook;
    pthread_t right_cook;

    check_pthread(pthread_create(&left_cook, NULL, greet, "left"),
                  "pthread_create");
    check_pthread(pthread_create(&right_cook, NULL, greet, "right"),
                  "pthread_create");

    puts("Hello from the main thread");

    check_pthread(pthread_join(left_cook, NULL), "pthread_join");
    check_pthread(pthread_join(right_cook, NULL), "pthread_join");
    return 0;
}
