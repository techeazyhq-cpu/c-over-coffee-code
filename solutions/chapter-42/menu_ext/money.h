#ifndef MONEY_H
#define MONEY_H

#include "status.h"

/*
 * Reads a price such as "2.50", "3" or "0.5" and stores it in cents.
 * On success, returns STATUS_OK and sets *out_cents.
 * On failure, returns a status and leaves *out_cents alone.
 */
NODISCARD status_t parse_cents(const char text[], int *const out_cents);

#endif /* MONEY_H */
