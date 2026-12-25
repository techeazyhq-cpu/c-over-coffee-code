#include <assert.h>
#include <stdio.h>

#include "shop.h"

int main(void)
{
    bank_account_t *account = bank_open("Shopper");
    shop_cart_t *cart = shop_cart_open();

    assert(account != NULL && cart != NULL);
    assert(bank_deposit(account, 1000) == BANK_OK);
    assert(shop_cart_add(cart, 450));
    assert(shop_cart_add(cart, 300));
    assert(!shop_cart_add(cart, 0));
    assert(shop_cart_count(cart) == 2 && shop_cart_total(cart) == 750);

    assert(shop_cart_pay(cart, account) == BANK_OK);
    assert(bank_balance(account) == 250);
    assert(shop_cart_count(cart) == 0);

    assert(shop_cart_add(cart, 400));
    assert(shop_cart_pay(cart, account) == BANK_ERR_NO_FUNDS);
    assert(bank_balance(account) == 250);          /* nothing was taken */
    assert(shop_cart_total(cart) == 400);          /* the cart is kept   */

    shop_cart_close(&cart);
    bank_close(&account);
    assert(cart == NULL && account == NULL);
    puts("shop tests passed");
    return 0;
}
