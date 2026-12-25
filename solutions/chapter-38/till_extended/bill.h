#ifndef BILL_H
#define BILL_H

#include <stdbool.h>
#include <stddef.h>

#define BILL_MAX_LINES 32

/* Adds one line to the bill. Returns false if the total would overflow
   or the bill is full. */
bool bill_add(const int price_cents);

/* Takes percent (0 to 100) off the current total. Returns false for a
   percent outside that range. */
bool bill_discount_percent(const int percent);

int bill_total_cents(void);
int bill_line_count(void);

/* The price of line number index (0 is the first). The bill keeps its
   lines private; this is the only way to read them. */
int bill_line_cents(const size_t index);

void bill_reset(void);

#endif
