#include "shop.h"

#include <stdlib.h>

#define CART_CAPACITY 16

struct shop_cart {
    cents_t prices[CART_CAPACITY];
    size_t count;
    cents_t total;
};

shop_cart_t *shop_cart_open(void)
{
    return calloc(1, sizeof(shop_cart_t));
}

void shop_cart_close(shop_cart_t **const cart)
{
    if (cart == NULL || *cart == NULL) {
        return;
    }
    free(*cart);
    *cart = NULL;
}

bool shop_cart_add(shop_cart_t *const cart, const cents_t price)
{
    if (price <= 0 || cart->count == CART_CAPACITY ||
        cart->total > CENTS_MAX - price) {
        return false;
    }
    cart->prices[cart->count++] = price;
    cart->total += price;
    return true;
}

size_t shop_cart_count(const shop_cart_t *const cart)
{
    return cart->count;
}

cents_t shop_cart_total(const shop_cart_t *const cart)
{
    return cart->total;
}

bank_status_t shop_cart_pay(shop_cart_t *const cart,
                            bank_account_t *const account)
{
    const bank_status_t status = bank_withdraw(account, cart->total);

    if (status == BANK_OK) {
        cart->count = 0;
        cart->total = 0;
    }
    return status;
}
