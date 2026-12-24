#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "check.h"

static int shelf = 7;                   /* a global: one copy for everyone */

static void *show(void *const arg)
{
    const char *const name = arg;
    int note = 0;                       /* a local: one copy per thread */

    printf("%-6s shelf at %p, own note at %p\n",
           name, (void *)&shelf, (void *)&note);
    nanosleep(&(const struct timespec){ .tv_nsec = 100 * 1000 * 1000 }, NULL);
    return NULL;                        /* both cooks are alive at once */
}

int main(void)
{
    int note = 0;
    int *const box = malloc(sizeof *box);
    pthread_attr_t attributes;
    size_t stack_bytes = 0;
    pthread_t left_cook;
    pthread_t right_cook;

    if (box == NULL) {
        return EXIT_FAILURE;
    }
    printf("%-6s shelf at %p, own note at %p, heap box at %p\n",
           "main", (void *)&shelf, (void *)&note, (void *)box);

    check_pthread(pthread_attr_init(&attributes), "pthread_attr_init");
    check_pthread(pthread_attr_getstacksize(&attributes, &stack_bytes),
                  "pthread_attr_getstacksize");
    printf("default stack size of a new thread: %zu KiB\n", stack_bytes / 1024);

    check_pthread(pthread_create(&left_cook, NULL, show, "left"), "create");
    check_pthread(pthread_create(&right_cook, NULL, show, "right"), "create");
    check_pthread(pthread_join(left_cook, NULL), "join");
    check_pthread(pthread_join(right_cook, NULL), "join");

    pthread_attr_destroy(&attributes);
    free(box);
    return 0;
}
