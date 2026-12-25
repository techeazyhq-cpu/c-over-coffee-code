#ifndef PARSE_ARGS_H
#define PARSE_ARGS_H

#include <errno.h>
#include <stdlib.h>

#define DECIMAL_BASE 10

/* Whole number from text. Returns 1 on success, 0 on bad or huge input. */
static inline int parse_long(const char *const text, long *const result)
{
    char *end = NULL;

    errno = 0;
    const long value = strtol(text, &end, DECIMAL_BASE);

    if (end == text || *end != '\0' || errno == ERANGE) {
        return 0;
    }
    *result = value;
    return 1;
}

/* Number with decimals from text. Returns 1 on success, 0 otherwise. */
static inline int parse_double(const char *const text, double *const result)
{
    char *end = NULL;

    errno = 0;
    const double value = strtod(text, &end);

    if (end == text || *end != '\0' || errno == ERANGE) {
        return 0;
    }
    *result = value;
    return 1;
}

#endif
