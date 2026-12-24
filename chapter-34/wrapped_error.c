#include <stdio.h>

typedef struct { int count; } cups_t;
typedef struct { int amount; } millilitres_t;

static cups_t refill(const cups_t cups)
{
    return (cups_t){cups.count + 1};
}

int main(void)
{
    const millilitres_t jug = {350};
    const cups_t wrong = refill(jug);   /* now the compiler objects */

    printf("cups after refill: %d\n", wrong.count);
    return 0;
}
