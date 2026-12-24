#include <stdio.h>

int main(void)
{
    int cups = 3;
    int mugs = 2;
    char grade = 'A';

    printf("cups  lives at %p, size %zu\n", (void *)&cups, sizeof cups);
    printf("mugs  lives at %p, size %zu\n", (void *)&mugs, sizeof mugs);
    printf("grade lives at %p, size %zu\n", (void *)&grade, sizeof grade);
    return 0;
}
