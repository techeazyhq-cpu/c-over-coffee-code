#ifndef CHECK_H
#define CHECK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The pthread functions return an error number (0 means success).
   They do not set errno, so we turn the number into text ourselves. */
static inline void check_pthread(const int error_number, const char what[])
{
    if (error_number != 0) {
        fprintf(stderr, "%s failed: %s\n", what, strerror(error_number));
        exit(EXIT_FAILURE);
    }
}

#endif
