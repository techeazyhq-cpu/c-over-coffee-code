#ifndef CENTS_H
#define CENTS_H

#include <limits.h>
#include <stdbool.h>
#include <stddef.h>

/* Money is counted in whole cents: 1250 means 12.50. */
typedef long long cents_t;

#define CENTS_MAX LLONG_MAX
#define CENTS_TEXT_SIZE 32

/*
 * Writes the amount as text, for example "12.05" or "-0.99", into text.
 * Returns false, and leaves text empty, if the text does not fit in size.
 */
bool cents_to_text(const cents_t amount, char *const text, const size_t size);

#endif /* CENTS_H */
