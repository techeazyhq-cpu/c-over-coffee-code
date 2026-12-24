#include <stdio.h>

int double_it(const int number)
{
    return number * 2;
}

int add_one(const int number)
{
    int result = number;

    result++;
    return result;
}

void announce(const int number)
{
    printf("announce: %d\n", number);
}

int main(void)
{
    const int start = 5;

    announce(add_one(start));
    announce(start);
    announce(double_it(add_one(start)));
    announce(add_one(double_it(start)));
    return 0;
}
