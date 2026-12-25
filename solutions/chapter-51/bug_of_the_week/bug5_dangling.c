#include <stdio.h>

static int *saved_counter;

static void make_counter(void)
{
    int counters[16] = {5};

    saved_counter = &counters[0];                  /* BUG: dies with the call */
}

static int unrelated(const int value)
{
    int scratch[16];

    for (int i = 0; i < 16; i++) {
        scratch[i] = value;
    }

    return scratch[0] + scratch[15];
}

int main(void)
{
    make_counter();
    printf("noise: %d\n", unrelated(40));
    printf("counter: %d (expected 5)\n", *saved_counter);
    return 0;
}
