#include <stdio.h>

#define ANNOUNCE_BAD(name) printf("order up: "); printf("%s\n", (name))
#define ANNOUNCE_OK(name)                 \
    do {                                  \
        printf("order up: ");             \
        printf("%s\n", (name));           \
    } while (0)

int main(void)
{
    const int shop_is_open = 0;

    if (shop_is_open)
        ANNOUNCE_BAD("latte");

    printf("--\n");

    if (shop_is_open)
        ANNOUNCE_OK("latte");
    return 0;
}
