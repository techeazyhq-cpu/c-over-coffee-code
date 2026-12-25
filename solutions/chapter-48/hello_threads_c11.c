#include <stdio.h>
#include <stdlib.h>
#include <threads.h>

#define COOK_COUNT 2

static mtx_t done_lock;
static cnd_t all_done;
static int cooks_done = 0;

static int greet(void *const name)              /* returns int, not void * */
{
    printf("Hello from the %s cook\n", (const char *)name);
    mtx_lock(&done_lock);
    cooks_done++;
    cnd_signal(&all_done);
    mtx_unlock(&done_lock);
    return 0;
}

int main(void)
{
    thrd_t cooks[COOK_COUNT];
    const char *const names[COOK_COUNT] = { "left", "right" };

    if (mtx_init(&done_lock, mtx_plain) != thrd_success
        || cnd_init(&all_done) != thrd_success) {
        return EXIT_FAILURE;
    }
    for (int i = 0; i < COOK_COUNT; i++) {
        if (thrd_create(&cooks[i], greet, (void *)names[i]) != thrd_success) {
            fputs("thrd_create failed\n", stderr);
            return EXIT_FAILURE;
        }
    }
    puts("Hello from the main thread");

    mtx_lock(&done_lock);
    while (cooks_done < COOK_COUNT) {           /* while, as with pthreads */
        cnd_wait(&all_done, &done_lock);
    }
    mtx_unlock(&done_lock);

    for (int i = 0; i < COOK_COUNT; i++) {
        int result = 0;

        thrd_join(cooks[i], &result);           /* the int the thread returned */
    }
    cnd_destroy(&all_done);
    mtx_destroy(&done_lock);
    return EXIT_SUCCESS;
}
