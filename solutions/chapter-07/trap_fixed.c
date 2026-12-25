#include <stdio.h>

int main(void)
{
    const int balance = -1;
    const int limit = 1;      /* same signed type on both sides */

    if (balance < limit) {
        printf("-1 is less than 1\n");
    } else {
        printf("-1 is NOT less than 1\n");
    }
    return 0;
}
