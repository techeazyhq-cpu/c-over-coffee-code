#include <stdio.h>

union locker {
    int whole;
    float decimal;
};

int main(void)
{
    /* The first member gets the value: whole = 42. */
    const union locker by_first = {42};

    /* A designated initializer names the member we mean. */
    const union locker by_name = {.decimal = 2.5f};

    /* Zero fills the first member, and the extra room is zero too. */
    const union locker empty = {0};

    printf("by_first.whole    = %d\n", by_first.whole);
    printf("by_name.decimal   = %.1f\n", by_name.decimal);
    printf("empty.whole       = %d\n", empty.whole);
    return 0;
}
