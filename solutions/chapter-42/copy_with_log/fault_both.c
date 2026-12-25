#include <errno.h>
#include <stddef.h>
#include <stdio.h>

#include "fault_both.h"

FILE *__real_fopen(const char *path, const char *mode);
void *__real_malloc(size_t size);

static unsigned long fopen_calls = 0;
static unsigned long fopen_fail_at = 0;
static unsigned long malloc_calls = 0;
static unsigned long malloc_fail_at = 0;

void fault_fopen_at(const unsigned long call_number)
{
    fopen_calls = 0;
    fopen_fail_at = call_number;
}

void fault_malloc_at(const unsigned long call_number)
{
    malloc_calls = 0;
    malloc_fail_at = call_number;
}

FILE *__wrap_fopen(const char *const path, const char *const mode)
{
    fopen_calls++;
    if (fopen_calls == fopen_fail_at) {
        errno = EACCES;
        return NULL;
    }
    return __real_fopen(path, mode);
}

void *__wrap_malloc(const size_t size)
{
    malloc_calls++;
    if (malloc_calls == malloc_fail_at) {
        errno = ENOMEM;
        return NULL;
    }
    return __real_malloc(size);
}
