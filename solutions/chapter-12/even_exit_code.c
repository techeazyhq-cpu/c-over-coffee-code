#include <stdio.h>

#define EXIT_EVEN 0
#define EXIT_ODD 1

int main(void)
{
    int number = 0;

    if (scanf("%d", &number) != 1) {
        return 2;   /* neither: not a number */
    }
    return number % 2 == 0 ? EXIT_EVEN : EXIT_ODD;
}
