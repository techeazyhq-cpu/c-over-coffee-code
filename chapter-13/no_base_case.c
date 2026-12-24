#include <stdio.h>

#define REPORT_EVERY 10000

void keep_going(const int depth)
{
    if (depth % REPORT_EVERY == 0) {
        printf("depth %d\n", depth);
        fflush(stdout);
    }
    keep_going(depth + 1);
}

int main(void)
{
    keep_going(1);
    return 0;
}
