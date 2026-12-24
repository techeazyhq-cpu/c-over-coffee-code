#include <stdio.h>

#define ORDER_SIZE 5

static int count_with_less_than(const int size)
{
    int times = 0;

    for (int cup = 0; cup < size; cup++) {
        times++;
    }
    return times;
}

static int count_with_less_equal(const int size)
{
    int times = 0;

    for (int cup = 0; cup <= size; cup++) {
        times++;
    }
    return times;
}

int main(void)
{
    printf("cup = 0; cup <  %d  runs %d times\n", ORDER_SIZE, count_with_less_than(ORDER_SIZE));
    printf("cup = 0; cup <= %d  runs %d times\n", ORDER_SIZE, count_with_less_equal(ORDER_SIZE));
    return 0;
}
