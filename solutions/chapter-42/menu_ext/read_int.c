#include <errno.h>
#include <limits.h>
#include <stdlib.h>

#include "read_int.h"

#define DECIMAL_BASE 10

status_t read_int(const char text[], int *const out_value)
{
    if (text[0] == '\0') {
        return STATUS_EMPTY_TEXT;
    }

    char *end = NULL;

    errno = 0;
    const long value = strtol(text, &end, DECIMAL_BASE);

    if (end == text || *end != '\0') {
        return STATUS_INVALID_CHARACTER;
    }
    if (errno == ERANGE) {
        return (value < 0) ? STATUS_TOO_SMALL : STATUS_TOO_BIG;
    }
    if (value > INT_MAX) {
        return STATUS_TOO_BIG;
    }
    if (value < INT_MIN) {
        return STATUS_TOO_SMALL;
    }
    *out_value = (int)value;
    return STATUS_OK;
}
