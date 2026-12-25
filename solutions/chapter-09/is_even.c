#include <stdbool.h>
#include <stdio.h>

/* -3 % 2 is -1 in C, so we compare with 0 and never with 1. */
static bool is_even(const int number)
{
    return number % 2 == 0;
}

int main(void)
{
    const int samples[] = {4, 7, 0, -3, -8};
    const size_t count = sizeof samples / sizeof samples[0];

    for (size_t i = 0; i < count; i++) {
        printf("%3d is %s\n", samples[i], is_even(samples[i]) ? "even" : "odd");
    }
    printf("-3 %% 2 = %d\n", -3 % 2);
    return 0;
}
