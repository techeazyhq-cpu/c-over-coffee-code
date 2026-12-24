#include <stdio.h>

int main(void)
{
    const int balance = -1;
    const unsigned int limit = 1;

    if (balance < limit) {
        printf("-1 is less than 1\n");
    } else {
        printf("-1 is NOT less than 1 (surprise!)\n");
    }
    return 0;
}
