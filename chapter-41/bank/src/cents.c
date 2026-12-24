#include "cents.h"

#include <stdio.h>

#define CENTS_PER_UNIT 100

bool cents_to_text(const cents_t amount, char *const text, const size_t size)
{
    const bool is_negative = amount < 0;
    const unsigned long long magnitude =
        is_negative ? 0ULL - (unsigned long long)amount
                    : (unsigned long long)amount;
    const int written = snprintf(text, size, "%s%llu.%02llu",
                                 is_negative ? "-" : "",
                                 magnitude / CENTS_PER_UNIT,
                                 magnitude % CENTS_PER_UNIT);

    if (written < 0 || (size_t)written >= size) {
        if (size > 0) {
            text[0] = '\0';
        }
        return false;
    }
    return true;
}
