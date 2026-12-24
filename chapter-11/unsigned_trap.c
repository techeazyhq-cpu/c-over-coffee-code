#include <stdio.h>

int main(void)
{
    for (unsigned int cups_left = 3; cups_left >= 0; cups_left--) {
        printf("%u cups left\n", cups_left);
    }
    return 0;
}
