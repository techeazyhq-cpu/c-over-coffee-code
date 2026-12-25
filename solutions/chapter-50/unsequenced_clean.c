#include <stdio.h>

#define TABLE_COUNT 4

int main(void)
{
    int i = 1;
    ++i;
    const int left = i;
    i++;
    const int right = i;
    const int sum = left + right;
    i = sum;
    printf("i = %d\n", i);

    int j = 1;
    int row[TABLE_COUNT] = {0, 0, 0, 0};
    const int slot = j;
    j++;
    row[slot] = slot;
    printf("row = %d %d %d %d\n", row[0], row[1], row[2], row[3]);
    return 0;
}
