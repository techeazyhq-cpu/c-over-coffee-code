#include <stdio.h>

#define LARGEST_SAFE_INPUT 20

unsigned long long factorial(const int number)
{
    if (number <= 1) {
        return 1;
    }
    return number * factorial(number - 1);
}

int main(void)
{
    for (int number = 0; number <= LARGEST_SAFE_INPUT; number++) {
        printf("%2d! = %llu\n", number, factorial(number));
    }
    return 0;
}
