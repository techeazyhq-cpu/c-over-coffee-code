#ifndef COPY_WITH_LOG_H
#define COPY_WITH_LOG_H

#include "status.h"

#define COPY_BUFFER_SIZE 4096

/*
 * Copies 'from' to 'to' and appends one line to the log file at 'log_path'.
 * Four resources are used: two files, a buffer and the log. On every path,
 * all of them are released.
 */
NODISCARD status_t copy_file_with_log(const char from[], const char to[],
                                      const char log_path[]);

#endif /* COPY_WITH_LOG_H */
