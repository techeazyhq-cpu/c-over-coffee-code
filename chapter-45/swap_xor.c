#include <stdio.h>

static void swap_xor(int *const first, int *const second)
{
    *first ^= *second;
    *second ^= *first;
    *first ^= *second;
}

static void swap_plain(int *const first, int *const second)
{
    const int saved = *first;

    *first = *second;
    *second = saved;
}

int main(void)
{
    int left = 12;
    int right = 34;

    swap_xor(&left, &right);
    printf("swap_xor of two variables: left = %d, right = %d\n", left, right);

    int same = 56;

    swap_plain(&same, &same);
    printf("swap_plain with the same variable twice: same = %d\n", same);

    swap_xor(&same, &same);
    printf("swap_xor with the same variable twice:   same = %d\n", same);
    return 0;
}
