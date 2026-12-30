#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>

static void *do_nothing(void *const unused)
{
    (void)unused;
    return NULL;
}

int main(void)
{
    pthread_attr_t attributes;
    pthread_t cook;

    pthread_attr_init(&attributes);
    const size_t silly_stack_bytes = (size_t)1 << 45;   /* 32 TiB: no way */
    pthread_attr_setstacksize(&attributes, silly_stack_bytes);

    errno = 0;
    const int error_number =
        pthread_create(&cook, &attributes, do_nothing, NULL);

    printf("pthread_create returned %d (%s)\n",
           error_number, strerror(error_number));
    printf("errno happens to be %d: a leftover from inside the library\n",
           errno);
    pthread_attr_destroy(&attributes);
    return 0;
}
