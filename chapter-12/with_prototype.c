#include <stdio.h>

double average_of_two(const double first, const double second);

int main(void)
{
    const double morning_sales = 120.50;
    const double evening_sales = 98.25;

    printf("Average sales: %.2f\n", average_of_two(morning_sales, evening_sales));
    return 0;
}

double average_of_two(const double first, const double second)
{
    return (first + second) / 2.0;
}
