#ifndef COPY_VERIFIED_H
#define COPY_VERIFIED_H

#include "status.h"

#define COPY_BUFFER_SIZE 4096

/* Copies 'from' to 'to' and checks that both files have the same size. */
NODISCARD status_t copy_file_verified(const char from[], const char to[]);

#endif /* COPY_VERIFIED_H */
