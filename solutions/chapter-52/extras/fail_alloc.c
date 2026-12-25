/* Exercise 21: fault injection with  -Wl,--wrap=malloc,--wrap=calloc,--wrap=realloc
   The environment variable FAIL_AT=N makes the Nth allocation fail.
   Link this file together with the program's own sources (see run_fault_tests.sh). */
#include <stdlib.h>

void *__real_malloc(size_t size);
void *__real_calloc(size_t count, size_t size);
void *__real_realloc(void *pointer, size_t size);

static long calls_so_far = 0;

static int should_fail(void)
{
    const char *const text = getenv("FAIL_AT");

    calls_so_far++;
    return text != NULL && calls_so_far == atol(text);
}

void *__wrap_malloc(size_t size)
{
    return should_fail() ? NULL : __real_malloc(size);
}

void *__wrap_calloc(size_t count, size_t size)
{
    return should_fail() ? NULL : __real_calloc(count, size);
}

void *__wrap_realloc(void *pointer, size_t size)
{
    return should_fail() ? NULL : __real_realloc(pointer, size);
}
