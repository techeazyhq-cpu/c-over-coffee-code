#ifndef DRINK_H
#define DRINK_H

#define PRICE_UNIT "cents"

/* Returns the price of a drink in cents, or -1 if we do not sell it. */
int drink_price(const char name[]);

#endif /* DRINK_H */
