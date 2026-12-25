#include <stdio.h>

#define BASE 10
#define START 10

static int sum_digits(const int number)
{
    int rest = number < 0 ? -number : number;
    int sum = 0;

    while (rest > 0) {
        sum += rest % BASE;   /* the last digit */
        rest /= BASE;         /* remove it */
    }
    return sum;
}

static void countdown_with_int(void)
{
    for (int i = START; i >= 1; i--) {
        printf("%d ", i);
    }
    printf("Liftoff!\n");
}

/* The trap: with unsigned, "i >= 0" is always true, because 0 - 1 wraps to the
   biggest number. We stop after a few laps here so you can see it. */
static void countdown_unsigned_trap(void)
{
    int laps = 0;

    for (unsigned int i = 3; i >= 0 && laps < 6; i--) {
        printf("%u ", i);
        laps++;
    }
    printf("... would never stop\n");
}

/* The fix: count from START down to 1 and test "i > 0", which is false at 0. */
static void countdown_unsigned_fixed(void)
{
    for (unsigned int i = START; i > 0; i--) {
        printf("%u ", i);
    }
    printf("Liftoff!\n");
}

int main(void)
{
    printf("sum_digits(4507) = %d\n", sum_digits(4507));
    countdown_with_int();
    countdown_unsigned_trap();
    countdown_unsigned_fixed();
    return 0;
}
