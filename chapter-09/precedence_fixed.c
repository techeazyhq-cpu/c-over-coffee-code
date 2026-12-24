#include <stdio.h>

int main(void)
{
    const int number = 6;

    if ((number & 1) == 0) {
        printf("%d is even\n", number);
    } else {
        printf("%d is odd\n", number);
    }
    return 0;
}
