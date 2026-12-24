#include <stdio.h>

/* Each wrapper is its own struct, so each is its own type. */
typedef struct { int count; } cups_t;
typedef struct { int amount; } millilitres_t;

static cups_t refill(const cups_t cups)
{
    return (cups_t){cups.count + 1};
}

int main(void)
{
    const cups_t cups = {2};
    const cups_t more = refill(cups);

    printf("cups after refill: %d\n", more.count);
    return 0;
}
