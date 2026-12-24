#include <stdio.h>

static int grind_beans(const int grams)
{
    const int doubled = grams * 2;

    printf("grinding %d grams\n", doubled);
    return doubled;
}

static int make_latte(const int grams)
{
    const int ground = grind_beans(grams);

    return ground + 1;
}

int main(void)
{
    const int result = make_latte(18);

    printf("result = %d\n", result);
    return 0;
}
