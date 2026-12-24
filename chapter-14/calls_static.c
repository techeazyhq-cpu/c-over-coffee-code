#include <stdio.h>

unsigned long long fib_counted(const int position)
{
    static unsigned long long call_count = 0;

    call_count++;
    if (position <= 1) {
        return position;
    }
    const unsigned long long result =
        fib_counted(position - 1) + fib_counted(position - 2);

    if (position == 10) {
        printf("calls so far: %llu\n", call_count);
    }
    return result;
}

int main(void)
{
    printf("fib(10) = %llu\n", fib_counted(10));
    return 0;
}
