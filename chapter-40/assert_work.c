#include <assert.h>
#include <stdio.h>

static int cups_left = 3;

static int take_cup(void)
{
    cups_left = cups_left - 1;
    return cups_left;
}

int main(void)
{
    assert(take_cup() >= 0);
    printf("cups left: %d\n", cups_left);
    return 0;
}
