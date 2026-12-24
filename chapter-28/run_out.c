#include <stdio.h>

#define REPORT_EVERY 50000

static int count_down(const int depth)
{
    if (depth % REPORT_EVERY == 0) {
        fprintf(stderr, "depth %d\n", depth);
    }
    return count_down(depth + 1) + 1;
}

int main(void)
{
    printf("answer: %d\n", count_down(0));
    return 0;
}
