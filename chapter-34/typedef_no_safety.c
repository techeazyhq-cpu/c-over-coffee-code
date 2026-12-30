#include <stdio.h>

typedef int cups_t;
typedef int millilitres_t;

static cups_t refill(const cups_t cups)
{
    return cups + 1;
}

int main(void)
{
    const millilitres_t jug = 350;
    const cups_t refilled = refill(jug);   /* millilitres where cups belong */

    printf("cups after refill: %d\n", refilled);
    return 0;
}
