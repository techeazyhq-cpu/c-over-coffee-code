#include <ctype.h>
#include <stddef.h>

#include "money.h"

#define CENTS_PER_DOLLAR 100
#define MAX_CENTS 100000000

static int digit_value(const char letter)
{
    return letter - '0';
}

status_t parse_cents(const char text[], int *const out_cents)
{
    if (text[0] == '\0') {
        return STATUS_EMPTY_TEXT;
    }

    if (text[0] == '-') {
        return STATUS_PRICE_NEGATIVE;
    }

    long cents = 0;
    size_t position = 0;
    int digit_count = 0;

    while (isdigit((unsigned char)text[position])) {
        cents = cents * 10 + digit_value(text[position]);
        if (cents * CENTS_PER_DOLLAR > MAX_CENTS) {
            return STATUS_TOO_BIG;
        }
        digit_count++;
        position++;
    }
    cents *= CENTS_PER_DOLLAR;

    if (text[position] == '.') {
        position++;

        int decimals = 0;
        int scale = CENTS_PER_DOLLAR / 10;

        while (isdigit((unsigned char)text[position])) {
            if (decimals == 2) {
                return STATUS_TOO_MANY_DECIMALS;
            }
            cents += (long)scale * digit_value(text[position]);
            scale /= 10;
            decimals++;
            digit_count++;
            position++;
        }
    }

    if (digit_count == 0 || text[position] != '\0') {
        return STATUS_INVALID_CHARACTER;
    }

    *out_cents = (int)cents;
    return STATUS_OK;
}
