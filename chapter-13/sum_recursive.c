#include <stdio.h>

#define BIG_COUNT 1000000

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

int main(void)
{
    printf("loop:      %lld\n", sum_loop(BIG_COUNT));
    printf("recursion: %lld\n", sum_recursive(BIG_COUNT));
    return 0;
}
