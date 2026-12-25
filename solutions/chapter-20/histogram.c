#include <stdio.h>

#define MARK_COUNT 10
#define BUCKET_COUNT 5
#define BUCKET_WIDTH 20
#define MAX_MARK 100

int main(void)
{
    int counters[BUCKET_COUNT] = {0};

    for (int i = 0; i < MARK_COUNT; i++) {
        int mark = 0;
        if (scanf("%d", &mark) != 1 || mark < 0 || mark > MAX_MARK) {
            printf("Marks must be whole numbers from 0 to %d.\n", MAX_MARK);
            return 1;
        }
        int bucket = mark / BUCKET_WIDTH;
        if (bucket >= BUCKET_COUNT) {
            bucket = BUCKET_COUNT - 1;
        }
        counters[bucket]++;
    }

    for (int b = 0; b < BUCKET_COUNT; b++) {
        const int low = b * BUCKET_WIDTH;
        const int high = (b == BUCKET_COUNT - 1) ? MAX_MARK : low + BUCKET_WIDTH - 1;
        printf("%3d to %3d: %d\n", low, high, counters[b]);
    }
    return 0;
}
