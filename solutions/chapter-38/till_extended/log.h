#ifndef LOG_H
#define LOG_H

#include <stdbool.h>

/* Shared switch: defined once in log.c, visible to every file. */
extern bool log_verbose;

void log_message(const char message[]);

#endif
