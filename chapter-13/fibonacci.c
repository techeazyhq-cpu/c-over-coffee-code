#include <stdio.h>
#include <time.h>

/* A global counter: it lets us count every call and see the cost. */
unsigned long long g_call_count = 0;

unsigned long long fib_recursive(const int position)
{
    g_call_count++;
    if (position <= 1) {
        return position;
    }
    return fib_recursive(position - 1) + fib_recursive(position - 2);
}

unsigned long long fib_loop(const int position)
{
    unsigned long long previous = 0;
    unsigned long long current = 1;

    if (position == 0) {
        return 0;
    }
    for (int step = 2; step <= position; step++) {
        const unsigned long long next = previous + current;
        previous = current;
        current = next;
    }
    return current;
}

void report(const int position)
{
    g_call_count = 0;
    const clock_t start = clock();
    const unsigned long long value = fib_recursive(position);
    const double seconds = (double)(clock() - start) / CLOCKS_PER_SEC;

    printf("fib(%2d) = %-9llu calls: %-10llu time: %.3f s\n",
           position, value, g_call_count, seconds);
}

int main(void)
{
    report(10);
    report(20);
    report(30);
    report(40);
    printf("fib_loop(40) = %llu\n", fib_loop(40));
    return 0;
}
