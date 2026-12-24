#include <stdio.h>

#define BEANS_PER_LATTE_GRAMS 18

void grind_beans(const int grams)
{
    printf("      grind_beans: grinding %d grams\n", grams);
}

void make_latte(const int grams)
{
    printf("    make_latte: start\n");
    grind_beans(grams);
    printf("    make_latte: done\n");
}

void prepare_order(const int latte_count)
{
    printf("  prepare_order: start\n");
    for (int latte = 0; latte < latte_count; latte++) {
        make_latte(BEANS_PER_LATTE_GRAMS);
    }
    printf("  prepare_order: done\n");
}

int main(void)
{
    printf("main: start\n");
    prepare_order(2);
    printf("main: done\n");
    return 0;
}
