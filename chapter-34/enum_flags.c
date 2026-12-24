#include <stdio.h>

/* Each extra owns one bit: 1, 2, 4. (1 << n means "a 1 moved n places
   to the left".) Different extras can then be combined in one number. */
enum extra {
    EXTRA_NONE = 0,
    EXTRA_MILK = 1 << 0,
    EXTRA_SUGAR = 1 << 1,
    EXTRA_SHOT = 1 << 2
};

static void print_extras(const int extras)
{
    printf("extras = %d:", extras);
    if (extras & EXTRA_MILK) {
        printf(" milk");
    }
    if (extras & EXTRA_SUGAR) {
        printf(" sugar");
    }
    if (extras & EXTRA_SHOT) {
        printf(" shot");
    }
    if (extras == EXTRA_NONE) {
        printf(" none");
    }
    printf("\n");
}

int main(void)
{
    const int plain = EXTRA_NONE;
    const int sweet_latte = EXTRA_MILK | EXTRA_SUGAR;
    const int strong = EXTRA_MILK | EXTRA_SHOT;

    print_extras(plain);
    print_extras(sweet_latte);
    print_extras(strong);
    return 0;
}
