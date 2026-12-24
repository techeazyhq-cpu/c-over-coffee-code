#include <stdio.h>

#define ROW_SIZE 4

int main(void)
{
    const int numbers[ROW_SIZE] = {10, 20, 30, 40};
    const char letters[ROW_SIZE] = {'L', 'A', 'T', 'E'};
    const double prices[ROW_SIZE] = {2.5, 3.0, 3.5, 4.0};

    const int *int_slip = numbers;
    const char *char_slip = letters;
    const double *double_slip = prices;

    printf("int rows    : p = %p   p + 1 = %p   p + 2 = %p\n",
           (const void *)int_slip,
           (const void *)(int_slip + 1),
           (const void *)(int_slip + 2));
    printf("char rows   : p = %p   p + 1 = %p   p + 2 = %p\n",
           (const void *)char_slip,
           (const void *)(char_slip + 1),
           (const void *)(char_slip + 2));
    printf("double rows : p = %p   p + 1 = %p   p + 2 = %p\n",
           (const void *)double_slip,
           (const void *)(double_slip + 1),
           (const void *)(double_slip + 2));
    return 0;
}
