#include <errno.h>
#include <stdio.h>

#include "fault_fopen.h"

FILE *__real_fopen(const char *path, const char *mode);

static unsigned long calls = 0;
static int pending_errno = 0;

void fault_fopen_fail_next(const int error_number)
{
    pending_errno = error_number;
}

unsigned long fault_fopen_calls(void)
{
    return calls;
}

FILE *__wrap_fopen(const char *const path, const char *const mode)
{
    calls++;
    if (pending_errno != 0) {
        errno = pending_errno;
        pending_errno = 0;
        return NULL;
    }
    return __real_fopen(path, mode);
}
