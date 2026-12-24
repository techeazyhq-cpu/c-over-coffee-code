#include <errno.h>
#include <stddef.h>

#include "fault.h"

void *__real_malloc(size_t size);
void *__real_realloc(void *old_block, size_t size);

static unsigned long calls = 0;
static unsigned long fail_number = 0;

void fault_fail_at(const unsigned long call_number)
{
    calls = 0;
    fail_number = call_number;
}

unsigned long fault_calls_so_far(void)
{
    return calls;
}

static int should_fail_now(void)
{
    calls++;
    return calls == fail_number;
}

void *__wrap_malloc(const size_t size)
{
    if (should_fail_now()) {
        errno = ENOMEM;
        return NULL;
    }
    return __real_malloc(size);
}

void *__wrap_realloc(void *const old_block, const size_t size)
{
    if (should_fail_now()) {
        errno = ENOMEM;
        return NULL;
    }
    return __real_realloc(old_block, size);
}
