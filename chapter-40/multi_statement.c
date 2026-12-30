#include <stdio.h>

#define ANNOUNCE_PLAIN(name) printf("order up: "); printf("%s\n", (name))
#define ANNOUNCE_WRAPPED(name)                \
    do {                                      \
        printf("order up: ");                 \
        printf("%s\n", (name));               \
    } while (0)

int main(void)
{
    const int shop_is_open = 0;

    if (shop_is_open)
        ANNOUNCE_PLAIN("latte");

    printf("--\n");

    if (shop_is_open)
        ANNOUNCE_WRAPPED("latte");
    return 0;
}
