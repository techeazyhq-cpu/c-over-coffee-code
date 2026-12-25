#ifndef RETRY_READ_H
#define RETRY_READ_H

#include <sys/types.h>

/*
 * Like read(), but starts again when a signal interrupts it (EINTR).
 * Every other error is returned at once, with errno set.
 * *out_retries counts how often it had to start again.
 */
ssize_t read_retry(const int descriptor, void *const buffer, const size_t size,
                   unsigned *const out_retries);

#endif /* RETRY_READ_H */
