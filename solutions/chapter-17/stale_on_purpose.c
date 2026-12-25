#include <stdio.h>

static int *saved_slip = NULL;
static int mugs_served = 0;

static void remember(void)
{
    int cups = 3;

    saved_slip = &cups;       /* the bug: cups dies when remember() ends */
}

static void busy_function(void)
{
    const int mugs = 99;
    const int saucers = 98;
    const int spoons = 97;

    mugs_served = mugs + saucers + spoons;
}

int main(void)
{
    remember();
    printf("before: %d\n", *saved_slip);    /* stale already */
    busy_function();
    printf("after:  %d\n", *saved_slip);
    return 0;
}
