#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DATE_COUNT 1000000
#define MIB (1024.0 * 1024.0)

struct plain_date {
    unsigned int day;
    unsigned int month;
    unsigned int year_since_2000;
};

struct packed_date {
    unsigned int day : 5;
    unsigned int month : 4;
    unsigned int year_since_2000 : 7;
};

static double seconds_since(const clock_t begin)
{
    return (double)(clock() - begin) / CLOCKS_PER_SEC;
}

int main(void)
{
    struct plain_date *const plain = malloc(DATE_COUNT * sizeof *plain);
    struct packed_date *const packed = malloc(DATE_COUNT * sizeof *packed);

    if (plain == NULL || packed == NULL) {
        free(plain);
        free(packed);
        return 1;
    }
    for (size_t index = 0; index < DATE_COUNT; index++) {
        plain[index] = (struct plain_date){1 + index % 28, 1 + index % 12, index % 100};
        packed[index] = (struct packed_date){.day = 1 + index % 28,
                                             .month = 1 + index % 12,
                                             .year_since_2000 = index % 100};
    }
    printf("plain : %.1f MiB, packed: %.1f MiB, saved %.1f MiB\n",
           (double)(DATE_COUNT * sizeof *plain) / MIB,
           (double)(DATE_COUNT * sizeof *packed) / MIB,
           (double)(DATE_COUNT * (sizeof *plain - sizeof *packed)) / MIB);

    unsigned long long total_plain = 0;
    unsigned long long total_packed = 0;
    clock_t begin = clock();

    for (int round = 0; round < 100; round++) {
        for (size_t index = 0; index < DATE_COUNT; index++) {
            total_plain += plain[index].day;
        }
    }
    const double plain_seconds = seconds_since(begin);

    begin = clock();
    for (int round = 0; round < 100; round++) {
        for (size_t index = 0; index < DATE_COUNT; index++) {
            total_packed += packed[index].day;
        }
    }
    printf("sum of days: %llu / %llu\n", total_plain, total_packed);
    printf("read 100 million days: plain %.3f s, bit field %.3f s\n",
           plain_seconds, seconds_since(begin));
    free(plain);
    free(packed);
    return 0;
}
