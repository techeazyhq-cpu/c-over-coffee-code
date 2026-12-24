#include <stdio.h>

void count_after(const int number)
{
    if (number == 0) {
        printf("Bottom reached. Now the calls return.\n");
        return;
    }
    count_after(number - 1);
    printf("%d\n", number);
}

int main(void)
{
    count_after(3);
    return 0;
}
