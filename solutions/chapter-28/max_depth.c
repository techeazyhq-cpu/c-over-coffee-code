#include <stdio.h>

#define REPORT_EVERY 1000
#define LOG_NAME "depth.log"

static int count_down(FILE *const log, const int depth)
{
    if (depth % REPORT_EVERY == 0) {
        fprintf(log, "%d\n", depth);
        fflush(log);
    }
    return count_down(log, depth + 1) + 1;
}

int main(void)
{
    FILE *const log = fopen(LOG_NAME, "w");

    if (log == NULL) {
        perror(LOG_NAME);
        return 1;
    }
    printf("answer: %d\n", count_down(log, 0));
    return 0;
}
