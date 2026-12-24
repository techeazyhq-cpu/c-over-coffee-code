#include <stdio.h>

#define SCORE_COUNT 5

static int double_it(const int value)
{
    return value * 2;
}

int main(void)
{
    int scores[SCORE_COUNT] = {90, 85, 70, 100, 65};
    char name[] = "Narmadha";
    double price = 3.5;
    int *const best = &scores[3];

    printf("%s: best %d, doubled %d, price %.2f\n", name, *best,
           double_it(*best), price);
    return 0;
}
