#include <stdio.h>

void count_down(const int number)
{
    if (number == 0) {
        printf("Lift off!\n");
        return;
    }
    printf("%d\n", number);
    count_down(number - 1);
}

int main(void)
{
    count_down(3);
    return 0;
}
