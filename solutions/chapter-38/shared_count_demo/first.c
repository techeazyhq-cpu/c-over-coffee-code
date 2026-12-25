#include <stdio.h>

int shared_count = 0;

void second_adds(void);

int main(void)
{
    shared_count = 10;
    second_adds();
    printf("shared_count = %d\n", shared_count);
    return 0;
}
