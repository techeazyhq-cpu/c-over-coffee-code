#include <stdio.h>

#define ANNOUNCE_PLAIN(name) printf("order up: "); printf("%s\n", (name))

int main(void)
{
    const int shop_is_open = 1;

    if (shop_is_open)
        ANNOUNCE_PLAIN("latte");
    else
        printf("closed\n");
    return 0;
}
