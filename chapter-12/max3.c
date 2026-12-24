#include <stdio.h>

int max_of_two(const int first, const int second)
{
    if (first > second) {
        return first;
    }
    return second;
}

int max_of_three(const int first, const int second, const int third)
{
    return max_of_two(max_of_two(first, second), third);
}

int main(void)
{
    printf("max_of_three(4, 9, 6)    = %d\n", max_of_three(4, 9, 6));
    printf("max_of_three(9, 4, 6)    = %d\n", max_of_three(9, 4, 6));
    printf("max_of_three(4, 6, 9)    = %d\n", max_of_three(4, 6, 9));
    printf("max_of_three(5, 5, 5)    = %d\n", max_of_three(5, 5, 5));
    printf("max_of_three(-4, -9, -6) = %d\n", max_of_three(-4, -9, -6));
    return 0;
}
