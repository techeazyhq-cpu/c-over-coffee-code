#ifndef COPY_COMMON_H
#define COPY_COMMON_H

#include "status.h"

#define COPY_BUFFER_SIZE 4096

/* Copies the file at 'from' to the file at 'to'. */
NODISCARD status_t copy_file(const char from[], const char to[]);

#endif /* COPY_COMMON_H */
