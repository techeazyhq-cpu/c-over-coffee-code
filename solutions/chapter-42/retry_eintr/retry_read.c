#include <errno.h>
#include <unistd.h>

#include "retry_read.h"

ssize_t read_retry(const int descriptor, void *const buffer, const size_t size,
                   unsigned *const out_retries)
{
    *out_retries = 0;
    for (;;) {
        const ssize_t count = read(descriptor, buffer, size);

        if (count >= 0) {
            return count;
        }
        if (errno != EINTR) {
            return -1;              /* a real error: the caller decides */
        }
        (*out_retries)++;
    }
}
