#ifndef READ_INT_H
#define READ_INT_H

#include "status.h"

/*
 * Reads a whole decimal int from 'text'.
 * Returns STATUS_EMPTY_TEXT for "", STATUS_INVALID_CHARACTER when there is no
 * digit or something follows the number, STATUS_TOO_BIG or STATUS_TOO_SMALL
 * when the value does not fit an int. *out_value is changed only on success.
 */
NODISCARD status_t read_int(const char text[], int *const out_value);

#endif /* READ_INT_H */
