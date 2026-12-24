#include <stdio.h>

int main(void)
{
    int i = 1;
    i = i++ + ++i;
    printf("i = %d\n", i);

    int j = 1;
    int row[4] = {0, 0, 0, 0};
    row[j] = j++;
    printf("row = %d %d %d %d\n", row[0], row[1], row[2], row[3]);
    return 0;
}
