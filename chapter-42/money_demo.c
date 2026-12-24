#include <stdio.h>

#include "money.h"

static void try_price(const char text[])
{
    int cents = 0;
    const status_t status = parse_cents(text, &cents);

    if (status == STATUS_OK) {
        printf("%-8s -> %d cents\n", text, cents);
    } else {
        printf("%-8s -> error: %s\n", text, status_text(status));
    }
}

int main(void)
{
    try_price("2.50");
    try_price("3");
    try_price("0.5");
    try_price("0");
    try_price("");
    try_price("abc");
    try_price("12abc");
    try_price("1.234");
    try_price("99999999");
    return 0;
}
