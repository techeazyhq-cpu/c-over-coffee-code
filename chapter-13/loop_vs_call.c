#include <stdio.h>
#include <time.h>

#define DEPTH 50000
#define REPEATS 20000

long long sum_recursive(const int last)
{
    if (last == 0) {
        return 0;
    }
    return last + sum_recursive(last - 1);
}

long long sum_loop(const int last)
{
    long long total = 0;
    for (int number = 1; number <= last; number++) {
        total += number;
    }
    return total;
}

double seconds_since(const clock_t start)
{
    return (double)(clock() - start) / CLOCKS_PER_SEC;
}

int main(void)
{
    long long check = 0;

    clock_t start = clock();
    for (int repeat = 0; repeat < REPEATS; repeat++) {
        check += sum_loop(DEPTH);
    }
    printf("loop:      %.3f s\n", seconds_since(start));

    start = clock();
    for (int repeat = 0; repeat < REPEATS; repeat++) {
        check += sum_recursive(DEPTH);
    }
    printf("recursion: %.3f s\n", seconds_since(start));

    printf("check value: %lld\n", check);
    return 0;
}
