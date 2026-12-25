#include <stdio.h>

int main(void)
{
    int cups_left = 3;

    if (cups_left = 0) {                           /* BUG: = instead of == */
        printf("sold out\n");
    } else {
        printf("%d cups left\n", cups_left);
    }
    return 0;
}
