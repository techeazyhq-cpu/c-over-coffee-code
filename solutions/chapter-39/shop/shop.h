#ifndef SHOP_H
#define SHOP_H

#include <stdbool.h>
#include <stddef.h>

#include "bank.h"

/* A shopping cart. Its inside is private: use only the functions below. */
typedef struct shop_cart shop_cart_t;

/* Returns NULL if memory is short. Give it back with shop_cart_close. */
shop_cart_t *shop_cart_open(void);

/* Frees the cart and sets the caller's pointer to NULL. NULL is fine. */
void shop_cart_close(shop_cart_t **const cart);

/* Adds an item. Returns false if the price is not above zero, the cart is
   full, or the total would overflow. */
bool shop_cart_add(shop_cart_t *const cart, const cents_t price);

size_t shop_cart_count(const shop_cart_t *const cart);
cents_t shop_cart_total(const shop_cart_t *const cart);

/* Takes the whole total from the account. The cart is emptied only when
   BANK_OK is returned; on any other status nothing has changed. */
bank_status_t shop_cart_pay(shop_cart_t *const cart,
                            bank_account_t *const account);

#endif /* SHOP_H */
