#include <stdio.h>

#define TABLE_COUNT 4

static const int table[TABLE_COUNT] = {10, 20, 30, 40};

static int exists_in_table(const int wanted)
{
    for (int i = 0; i <= TABLE_COUNT; i++) {
        printf("i=%d\n", i);
        if (table[i] == wanted) {
            return 1;
        }
    }
    return 0;
}

int main(void)
{
    printf("is 20 in the table? %d\n", exists_in_table(20));
    printf("is 99 in the table? %d\n", exists_in_table(99));
    return 0;
}
