#ifndef BILL_H
#define BILL_H

#include <stdbool.h>

/* Adds one line to the bill. Returns false if the total would overflow. */
bool bill_add(const int price_cents);

int bill_total_cents(void);
int bill_line_count(void);
void bill_reset(void);

#endif
